# Ir77Edit

Implements [IIr77Edit](/scene/interfaces/edit). Edit mode: the edit mesh, its selection, the cage, grabs and history.

| | |
|---|---|
| Header | `Scene/runtime/Ir77Edit.hpp` |
| Created by | World |
| Shaders | `edit_faces.vert`, `edit_edges.vert`, `edit_points.vert`, `edit.frag` |
| Pipelines | The three edit pipelines, and `"edit.gizmo"` through [Gizmo](/scene/runtime/gizmo) |

## Data

| Member | Holds |
|---|---|
| `m_mesh` | The edit mesh, in the model's own space: vertices, edges, faces |
| `m_flags`, `m_point_start` | Per edit vertex: `EDIT_SELECTED`, and its first point on the GPU |
| `m_mode` | Vertex, edge or face |
| `m_meshes`, `m_asset`, `m_instance_base` | The model's mesh, its renderer asset, its first `models[]` slot |
| `m_vertices`, `m_indices`, `m_ranges` (and `_skinned`) | Working copies of both streams |
| `m_bones`, `m_bone_bases` | The rest palette: skinned edits go back through it |
| `m_triangles`, `m_vertex_triangles` | Per stream: triangles, and the triangles around each vertex (for normals) |
| `m_source_vertex`, `m_source_group`, `m_skin_base` | Stream vertex → edit vertex, mesh group and palette base |
| `m_range_occludes`, `m_face_occludes` | What hides what's behind it: every material but BLEND |
| `m_original_normals` | Per stream, as the cage was built |
| `m_points_cpu` | The points buffer as uploaded. A grab rewrites it. |
| `m_grab`, `m_grab_moves` | The grab under way |
| `m_undo`, `m_redo`, `m_modified` | History, capped at `EDIT_UNDO_STEPS` (256) |
| `m_points`, `m_edges`, `m_faces`, `m_flags_gpu` | The cage's storage buffers, and their counts |
| `m_*_pipeline`, `m_missing` | The edit pipelines, and whether their absence was reported |

## CreateCage

1. **The edit mesh.** One vertex per position per mesh: a glTF vertex split at a UV or normal seam is one edit vertex, which keeps every stream vertex it stands for. Every triangle side once is an edge. Every triangle is a face.
2. **Skinned geometry** is posed by the rest palette, the same sum `skinned.vert` makes ([Skinning](/scene/runtime/skinning)).
3. **Occlusion**: ranges with a BLEND material don't hide what's behind them. MASK counts as solid.
4. **The cage**: `Ir77EditPoint`s (32 bytes, std430: instance-space position, `models[]` slot, edit vertex) one per edit vertex per instance, then edges, faces, and one flag per vertex.

## Selecting

- The selection is always vertices. An edge or face shows selected when all its vertices are.
- **Visible** means not behind an occluding face. A box select rasterises every occluding face into a CPU depth buffer over the box, with z/w interpolated on screen. A face with a corner behind the eye is left out.
- Only the flags go back up after a selection change.

## A grab

Each `MoveGrab` rewrites, in order:

1. The edit vertices.
2. Every stream vertex behind them. Skinned ones go back through their rest skin matrix into the bind pose.
3. The normals around the move. Split vertices that shared a normal stay smooth, and hard edges stay hard.
4. The cage's points.
5. The renderer's copy of only the stretch of each stream that changed.

`EndGrab(true)` puts the result into the model's [Mesh](/scene/runtime/mesh) and pushes an undo step: every stream vertex it touched, before and after. `EndGrab(false)` puts back exactly what it found.

## Drawing

`AppendDraws` gives selected faces (tinted), edges, then points in vertex mode. World puts them in the transparent list, after the model's own transparent draws, so a BLEND model never washes its cage out. The cage is placed through the frame's `models[]` table, so it follows the model with no rebuild.

::: warning
The class comment's opening paragraph says World adds the draws "to every window's opaque list after the grid". Its own per-frame line, and World, use the transparent list. The comment's `CreateCage(meshes, instance_base, bones, bone_bases)` is also missing the `materials` and `asset` parameters.
:::

## See also

[IIr77Edit](/scene/interfaces/edit) · [Ir77Gizmo](/scene/runtime/gizmo) · [Ir77World](/scene/runtime/world) · [Types: edit mode](/scene/types#edit-mode)
