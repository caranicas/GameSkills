"""Blender background renderer. Select the figure by its render-visible collections."""
import argparse
import json
import math
import sys
from pathlib import Path

import bpy
from mathutils import Vector

sys.path.insert(0, str(Path(__file__).resolve().parent))
from surface_assignments import used_materials

parser = argparse.ArgumentParser()
parser.add_argument("--out", type=Path, required=True)
parser.add_argument("--collection", action="append", required=True)
parser.add_argument("--angles", default="0,-38,90,145,180,-90,38")
parser.add_argument("--head-fraction", type=float, default=.90)
parser.add_argument("--front-angle", type=float, default=0)
parser.add_argument("--look", choices=["clay", "basecolor", "material", "relit"], default="clay")
args = parser.parse_args(sys.argv[sys.argv.index("--") + 1:])
scene = bpy.context.scene
# The selected review layer and camera should determine the pixels, including in authored scenes with compositing.
for layer in scene.view_layers:
    layer.use = layer == bpy.context.view_layer
bpy.context.view_layer.material_override = None
scene.render.use_compositing = False
scene.render.use_sequencer = False
scene.render.use_border = False
scene.render.use_multiview = False
if scene.camera is None:
    camera = bpy.data.objects.new("Diagnostic camera", bpy.data.cameras.new("Diagnostic camera"))
    scene.collection.objects.link(camera)
    scene.camera = camera
pieces = set()
for name in args.collection:
    collection = bpy.data.collections[name]
    pieces.update(obj for obj in collection.all_objects if obj.name in scene.objects)
pieces = {obj for obj in pieces if obj.type in {"MESH", "CURVE", "SURFACE"} and not obj.hide_render}
if not pieces:
    raise ValueError("No render-visible figure geometry in the selected collections")
for obj in scene.objects:
    if obj.type not in {"CAMERA", "LIGHT"} and obj not in pieces:
        obj.hide_render = True
corners = [obj.matrix_world @ Vector(p) for obj in pieces for p in obj.bound_box]
low = min(p.z for p in corners)
high = max(p.z for p in corners)
height = high - low
xy = [(min(p[k] for p in corners) + max(p[k] for p in corners)) / 2 for k in (0, 1)]
args.out.mkdir(parents=True, exist_ok=True)
scene.render.engine = "CYCLES"
scene.cycles.samples = 5
scene.cycles.use_denoising = True
try:
    prefs = bpy.context.preferences.addons["cycles"].preferences
    prefs.compute_device_type = "OPTIX"
    prefs.get_devices()
    if any(dev.type == "OPTIX" for dev in prefs.devices):
        for dev in prefs.devices:
            dev.use = dev.type == "OPTIX"
        scene.cycles.device = "GPU"
except (TypeError, RuntimeError):
    pass
# Create a consistent broad key and fill for files with different review stages.
for obj in scene.objects:
    if obj.type == "LIGHT":
        obj.hide_render = True
for name, position, power, size in [
    ("Clay key", (-1.7, -2.1, 2.6), 215, 1.25),
    ("Clay fill", (1.4, -.8, 1.5), 65, 1.4),
    ("Clay rim", (.4, 1.6, 1.9), 95, 1.0),
]:
    lamp = bpy.data.lights.new(name, "AREA")
    lamp.energy = power * height**2
    lamp.shape = "DISK"
    lamp.size = size * height
    obj = bpy.data.objects.new(name, lamp)
    scene.collection.objects.link(obj)
    light_offset = Vector(position)
    if args.look == "relit":
        light_offset.x = -light_offset.x
    obj.location = Vector((xy[0], xy[1], low)) + light_offset * height
    obj.rotation_euler = (Vector((*xy, low + .65 * height)) - obj.location).to_track_quat("-Z", "Y").to_euler()
world = bpy.data.worlds.new("Clay environment")
world.use_nodes = True
world.node_tree.nodes["Background"].inputs["Strength"].default_value = .20
scene.world = world
clay = bpy.data.materials.new("Review clay")
clay.use_nodes = True
bsdf = clay.node_tree.nodes["Principled BSDF"]
bsdf.inputs["Base Color"].default_value = (.37, .37, .37, 1)
bsdf.inputs["Roughness"].default_value = .92
if args.look == "clay":
    bpy.context.view_layer.material_override = clay
    for obj in pieces:
        for slot in obj.material_slots:
            slot.material = clay
elif args.look == "basecolor":
    for material in used_materials(pieces) - {None}:
        if not material.use_nodes:
            color = tuple(material.diffuse_color)
            material.use_nodes = True
            material.node_tree.nodes["Principled BSDF"].inputs["Base Color"].default_value = color
        tree = material.node_tree
        output = next(n for n in tree.nodes if n.type == "OUTPUT_MATERIAL" and n.is_active_output)
        surface = output.inputs["Surface"]
        shader = surface.links[0].from_node if surface.is_linked else None
        if not shader or shader.type != "BSDF_PRINCIPLED":
            raise ValueError(f"Inspect the base-color source for {material.name}")
        socket = shader.inputs["Base Color"]
        emission = tree.nodes.new("ShaderNodeEmission")
        if socket.is_linked:
            tree.links.new(socket.links[0].from_socket, emission.inputs["Color"])
        else:
            emission.inputs["Color"].default_value = socket.default_value
        tree.links.new(emission.outputs[0], surface)
    scene.view_settings.view_transform = "Standard"
    scene.view_settings.look = "None"
    scene.view_settings.exposure = 0
    scene.view_settings.gamma = 1
scene.render.film_transparent = True
scene.render.image_settings.file_format = "PNG"
scene.render.image_settings.color_mode = "RGBA"
scene.render.resolution_percentage = 100
scene.camera.data.type = "ORTHO"
angles = [float(v) for v in args.angles.split(",")]
for is_head, sequence in [(False, angles), (True, [0, 38, 90, -90])]:
    for idx, angle in enumerate(sequence):
        target = Vector((*xy, low + height * (args.head_fraction if is_head else .5)))
        azimuth = math.radians(angle + args.front_angle)
        camera = scene.camera
        camera.location = target + height * Vector((4 * math.sin(azimuth), -4 * math.cos(azimuth), 0))
        camera.rotation_euler = (target - camera.location).to_track_quat("-Z", "Y").to_euler()
        camera.data.ortho_scale = height * (.27 if is_head else 1.06)
        scene.render.resolution_x = 380 if is_head else 300
        scene.render.resolution_y = 380 if is_head else 500
        filename = ("head" if is_head else "body") + f"-{idx}.png"
        scene.render.filepath = str(args.out / filename)
        bpy.ops.render.render(write_still=True)
receipt = dict(look=args.look, source=bpy.data.filepath, collections=args.collection, objects=sorted(o.name for o in pieces),
               angles=angles, head_angles=[0, 38, 90, -90], height=height, head_fraction=args.head_fraction)
(args.out / (args.look + ".json")).write_text(json.dumps(receipt, indent=2), encoding="utf-8")
