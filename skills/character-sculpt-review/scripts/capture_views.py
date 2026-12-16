"""Render one saved sculpt for a review recipe. Run inside background Blender."""
import json
import math
import sys
from pathlib import Path

import bpy
from mathutils import Vector


def render(recipe, output, silhouettes=False):
    scene = bpy.context.scene
    if silhouettes:
        output = output.resolve()
        scene.render.use_persistent_data = True
        scene.cycles.max_bounces = 0
        if len(recipe["views"]) != 7:
            raise ValueError("Supply seven cameras in turnaround order")
        output.mkdir(parents=True, exist_ok=False)
        if "frame" in recipe:
            scene.frame_set(recipe["frame"])
    camera_data = bpy.data.cameras.new("Review orthographic camera")
    camera = bpy.data.objects.new("Review orthographic camera", camera_data)
    scene.collection.objects.link(camera)
    scene.camera = camera
    camera_data.type = "ORTHO"
    scene.render.engine = "CYCLES"
    scene.cycles.device = "CPU"
    scene.cycles.samples = 4 if silhouettes else 16
    scene.cycles.seed = 0
    scene.cycles.use_animated_seed = False
    scene.cycles.use_denoising = not silhouettes
    for obj in scene.objects:
        if obj.type == "LIGHT":
            obj.hide_render = True
    world = bpy.data.worlds.new("Review ambient fill")
    world.use_nodes = True
    world.node_tree.nodes["Background"].inputs["Color"].default_value = (.32, .32, .32, 1)
    world.node_tree.nodes["Background"].inputs["Strength"].default_value = .8
    scene.world = world
    lamp = bpy.data.lights.new("Review directional key", "SUN")
    lamp.energy = 3
    lamp.angle = math.radians(12)
    key = bpy.data.objects.new(lamp.name, lamp)
    scene.collection.objects.link(key)
    clay = bpy.data.materials.new("Neutral review clay")
    clay.use_nodes = True
    shader = clay.node_tree.nodes["Principled BSDF"]
    shader.inputs["Base Color"].default_value = (.34, .34, .34, 1)
    shader.inputs["Roughness"].default_value = .9
    layer = bpy.context.view_layer
    for other in scene.view_layers:
        other.use = other == layer
    scene.view_settings.view_transform = "Standard"
    scene.view_settings.look = "None"
    scene.view_settings.exposure = 0
    scene.view_settings.gamma = 1
    scene.view_settings.use_curve_mapping = False
    scene.display_settings.display_device = "sRGB"
    settings = scene.render
    settings.use_compositing = False
    settings.use_sequencer = False
    settings.use_border = False
    settings.use_multiview = False
    settings.film_transparent = silhouettes
    settings.pixel_aspect_x = settings.pixel_aspect_y = 1
    settings.resolution_percentage = 100
    settings.image_settings.file_format = "PNG"
    settings.image_settings.color_mode = "RGBA" if silhouettes else "RGB"
    settings.image_settings.color_depth = "8"
    settings.resolution_x = settings.resolution_y = recipe.get("pixels", 480)
    for index, view in enumerate(recipe["views"]):
        focus = Vector(view["focus"])
        angle = math.radians(view["angle"])
        elevation = math.radians(view.get("elevation", 0))
        horizontal = math.cos(elevation)
        direction = Vector((math.sin(angle) * horizontal, -math.cos(angle) * horizontal, math.sin(elevation)))
        scale = view["scale"]
        camera_data.ortho_scale = scale
        camera_data.clip_start = scale / 1000
        camera_data.clip_end = scale * 40
        camera.location = focus + direction * scale * 10
        camera.rotation_euler = (-direction).to_track_quat("-Z", "Y").to_euler()
        layer.material_override = clay if view.get("clay") else None
        azimuth = angle + math.radians(view.get("light_angle", -35))
        to_key = Vector((math.sin(azimuth), -math.cos(azimuth), .85))
        key.rotation_euler = (-to_key).to_track_quat("-Z", "Y").to_euler()
        settings.filepath = str(output / f"{index:02}.png")
        bpy.ops.render.render(write_still=True)


if __name__ == "__main__":
    import argparse

    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("recipe", type=Path)
    parser.add_argument("output", type=Path)
    parser.add_argument("--silhouettes", action="store_true", help="Capture seven transparent PNGs")
    args = parser.parse_args(sys.argv[sys.argv.index("--") + 1:])
    render(json.loads(args.recipe.read_text(encoding="utf-8-sig")), args.output, args.silhouettes)
