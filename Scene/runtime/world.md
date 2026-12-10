# Ir77World

Implements [IIr77World](/scene/interfaces/world). The module's centre: it owns the entities and every peer, and builds each frame.

| | |
|---|---|
| Header | `Scene/runtime/Ir77World.hpp` |
| Created by | The scene server, with Graph wired to it |
| Talks to | PeregrineV's server (direct, one way), Fields' server (direct, one way) |

## Data

| Member | Holds |
|---|---|
| `m_view`, `m_lighting`, `m_edit`, `m_gizmo` | The peers, made in the constructor. Edit gets `m_gizmo`. |
| `m_renderer`, `m_fields` | PeregrineV's and Fields' servers |
| `m_entities` | By runtime id. Id 0 is the scene file. Ids are never reused. Each holds its Model, path, renderer asset, TRS, visibility and `geometry_dirty`. |
| `m_lights` | World lights by id, with the entity each came from (`UINT32_MAX` when the UI placed it) |
| `m_edit_entity`, `m_edit_clips` | The model in edit mode, and what it was playing |
| `m_outline_entity` | The selection outline |
| `m_object_gizmo_shown`, `m_object_world` | The object gizmo and its placement |
| `m_grab_view` | The view a grab started in |
| the field box | Last bounds sent to Lighting, so it's only resent on change |
| view size, `m_background` (sRGB), grid flag | Settings |
| `m_frame`, frame number | The frame being built, reused each time |
| warnings | This scene's, plus the module's (a missing grid pipeline) |

## Loading

`CreateScene` clears entities and lights, then loads the file as entity 0. `ImportEntity` loads one more. Either way:

1. A new Model parses the file (`ParseAsset`). A failure is logged and added to the warnings.
2. The model's components become one `Ir77PVAssetBundle`: both mesh streams and their ranges, materials, textures. `LoadAsset` gives back the renderer's asset id.
3. The file's lights become world lights when asked. For `CreateScene`, the file's cameras go to View (`SetCameras`), when asked.
4. Bounds go to View and Lighting. Lighting rebuilds its lights.
5. Clips start playing: every clip, looped.

## The frame

`CreateFrame` runs in this order:

1. Every entity's instance transforms (root transform applied) and packed bones go into the frame.
2. Fields compute. When the field box changed, it goes to `Lighting::SetFieldBounds`.
3. Lighting writes lights and shadow matrices. The field adds its shadow draws per tile.
4. Every window: `View::WriteCameras` for its areas, then the opaque, shadow and transparent draws, with the field's through `m_fields->AppendDraws`. The grid goes after the opaque geometry, before anything transparent.
5. The background is converted from sRGB to linear.
6. The edit cage goes into the transparent list, after the model's own transparent draws.
7. The edit gizmo, then the object gizmo, last.
8. `SubmitFrame`.

## Edit mode

`SetEditEntity` stores the model's playing clips, stops them, and builds the cage with `Edit::CreateCage`, passing the model's mesh, materials, asset, first `models[]` slot and rest palette. Leaving calls `ReleaseCage` and restarts the clips from the beginning.

A confirmed grab marks the entity `geometry_dirty`. `CommitEdits` then, per dirty file:

1. Builds overrides keyed by (glTF mesh, primitive) from the mesh's vertex origins.
2. Calls [Flatten](/scene/flatten)'s `Rewrite` with the original file and the overrides.
3. Writes the `.glb`, calls `Edit::MarkSaved`, and updates other entities on the same file.

## See also

[IIr77World](/scene/interfaces/world) · [Ir77Model](/scene/runtime/model) · [Ir77Edit](/scene/runtime/edit) · [Server](/scene/server)
