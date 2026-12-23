"""Find materials assigned to evaluated surfaces in a background Blender job."""

import bpy


def used_materials(objects):
    """Include modifier and curve assignments while skipping empty slots."""
    objects = tuple(objects)
    overrides = [
        (modifier, modifier.show_viewport)
        for obj in objects
        for modifier in obj.modifiers
        if modifier.show_viewport != modifier.show_render
    ]
    materials = set()
    try:
        # The context depsgraph uses viewport settings, so match render enable flags.
        for modifier, _ in overrides:
            modifier.show_viewport = modifier.show_render
        depsgraph = bpy.context.evaluated_depsgraph_get()
        for obj in objects:
            evaluated = obj.evaluated_get(depsgraph)
            mesh = evaluated.to_mesh()
            if mesh is None:
                continue
            try:
                slots = evaluated.material_slots
                for index in {face.material_index for face in mesh.polygons}:
                    material = slots[index].material if index < len(slots) else None
                    materials.add(material.original if material is not None else None)
            finally:
                evaluated.to_mesh_clear()
    finally:
        for modifier, previous in overrides:
            modifier.show_viewport = previous
    return materials
