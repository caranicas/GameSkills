# Character room

Open [IdeaLab.uproject](IdeaLab/IdeaLab.uproject) in Unreal Engine 5.8. The startup map places all three textured characters on a neutral checkerboard floor. Press **Play** to use the viewer.

| Control | Action |
| --- | --- |
| **Wick**, **Bram**, **Tansy** | Focus on a character. **All** returns to the lineup. |
| Clip name | Choose the character's animation. |
| **Play** / **Stop** | Start the selected clip or reset it to its first frame. Other characters keep their own playback state. |
| Right-drag / scroll wheel | Orbit / zoom. |
| **Assets** | Inspect the selected character's mesh, skeleton, clips, materials and textures. Select a texture for a preview. During Play in Editor, **Open asset editor** opens the selected Unreal asset. |

| Character | Animation clips | Editable source |
| --- | --- | --- |
| Wick | Lantern idle, Lamptender greeting | [Blender model](../examples/wick/wick.blend) |
| Bram | Pie waddle | [Painted Blender model](../examples/bram/bram-painted.blend) |
| Tansy | Woodland trot, Truffle hunt | [Blender model](../examples/tansy/tansy.blend) |

In the Content Browser, open **Content → CharacterRoom → Characters** to browse the imported assets directly. The placed actors also expose their mesh and clip lists in the Details panel.

On a fresh checkout, build the **IdeaLabEditor** target for **Win64 / Development** with the Unreal 5.8 C++ toolchain. The room uses a small native viewer module and ordinary editable Unreal content.
