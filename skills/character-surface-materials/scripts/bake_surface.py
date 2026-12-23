"""Bake authored Principled inputs onto an existing non-overlapping UV atlas in background Blender."""
import argparse
from pathlib import Path
import sys
import tempfile

import bpy

sys.path.insert(0, str(Path(__file__).resolve().parent))
from bake_outputs import publish_maps
from surface_assignments import used_materials

parser = argparse.ArgumentParser()
parser.add_argument("--object", required=True)
parser.add_argument("--uv", required=True)
parser.add_argument("--out", type=Path, required=True)
parser.add_argument("--name", default="Surface")
parser.add_argument("--size", type=int, default=2048)
parser.add_argument("--margin", type=int, default=12)
parser.add_argument("--maps", nargs="+", choices=["basecolor", "roughness", "metallic"], default=["basecolor"])
args = parser.parse_args(sys.argv[sys.argv.index("--") + 1:])
if Path(args.name).name != args.name or args.size < 32 or args.margin < 1:
    raise ValueError("Supply a texture basename, resolution and positive seam margin")
obj = bpy.context.scene.objects[args.object]
if obj.type != "MESH" or args.uv not in obj.data.uv_layers:
    raise ValueError("Choose a mesh and its explicit destination UV layer")
args.out.mkdir(parents=True, exist_ok=True)
channels = {"basecolor": "Base Color", "roughness": "Roughness", "metallic": "Metallic"}
outputs = {key: args.out / f"{args.name}_{key}.png" for key in dict.fromkeys(args.maps)}
if any(file.exists() for file in outputs.values()):
    raise FileExistsError("Choose a new output directory or map basename for this study")
scene = bpy.context.scene
scene.render.engine = "CYCLES"
scene.cycles.samples = 1
scene.render.bake.use_selected_to_active = False
scene.render.bake.margin = args.margin
scene.render.bake.target = "IMAGE_TEXTURES"
obj.data.uv_layers.active = obj.data.uv_layers[args.uv]
bpy.ops.object.select_all(action="DESELECT")
obj.select_set(True)
bpy.context.view_layer.objects.active = obj
bindings = []
for material in used_materials([obj]):
    if material is None or not material.use_nodes:
        raise ValueError("Each used slot must have a node-based Principled surface")
    tree = material.node_tree
    output = next(n for n in tree.nodes if n.type == "OUTPUT_MATERIAL" and n.is_active_output)
    surface = output.inputs["Surface"]
    shader = surface.links[0].from_node if surface.is_linked else None
    if not shader or shader.type != "BSDF_PRINCIPLED":
        raise ValueError(f"Resolve the surface shader for {material.name} before baking")
    emission = tree.nodes.new("ShaderNodeEmission")
    tree.links.new(emission.outputs[0], surface)
    target = tree.nodes.new("ShaderNodeTexImage")
    tree.nodes.active = target
    scalar = tree.nodes.new("ShaderNodeMath")
    scalar.operation = "MULTIPLY"
    scalar.inputs[1].default_value = 1.0
    bindings.append((tree, shader, emission, target, scalar))
if not bindings:
    raise ValueError("The mesh has no material assigned to a face")
with tempfile.TemporaryDirectory(dir=args.out) as folder:
    for key, destination in outputs.items():
        img = bpy.data.images.new(destination.stem, width=args.size, height=args.size, alpha=False,
                                   is_data=key != "basecolor")
        img.colorspace_settings.name = "sRGB" if key == "basecolor" else "Non-Color"
        for tree, shader, emission, target, scalar in bindings:
            source = shader.inputs[channels[key]]
            socket = emission.inputs["Color"]
            for link in list(socket.links):
                tree.links.remove(link)
            if source.is_linked:
                upstream = source.links[0].from_socket
                if key != "basecolor":
                    # Match the Principled float socket's implicit conversion before emission.
                    tree.links.new(upstream, scalar.inputs[0])
                    upstream = scalar.outputs[0]
                tree.links.new(upstream, socket)
            elif key == "basecolor":
                socket.default_value = source.default_value
            else:
                value = source.default_value
                socket.default_value = (value, value, value, 1)
            target.image = img
            tree.nodes.active = target
        result = bpy.ops.object.bake(type="EMIT", uv_layer=args.uv, margin=args.margin)
        if "FINISHED" not in result:
            raise RuntimeError(f"Bake failed for {key}")
        img.filepath_raw = str(Path(folder) / destination.name)
        img.file_format = "PNG"
        img.save()
        if not Path(img.filepath_raw).is_file():
            raise IOError(f"No pixels written for {key}")
    publish_maps(Path(folder), outputs.values())
print("Baked", ", ".join(str(file) for file in outputs.values()))
