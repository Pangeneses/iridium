# IIr77World

The Scene module's work. It owns and wires the entities (one Model each), View, Lighting, Edit and Gizmo. It draws the fields module into its frame. It hands the renderer each file as one asset, and each frame as one frame.

| | |
|---|---|
| Header | `Scene/interface/IIr77World.hpp` |
| GUID | `GUIDIIr77World` |
| Implemented by | [Ir77World](/scene/runtime/world) |
| Owned by | The scene server. Graph drives it. |

## Lifetime

```
SetRenderer / SetViewSize -> CreateScene -> [ImportEntity / RemoveEntity / SetEntityTransform, AddLight / SetLight / RemoveLight]
per frame: Update(dt) -> CreateFrame(seconds)
```

## Members

### Wiring and settings

| Member | Does |
|---|---|
| `SetRenderer(peregrine)` | PeregrineV's server: where each asset (`LoadAsset`) and each frame (`SubmitFrame`) goes. Its forwarding methods are the only way into the renderer. |
| `SetField(fields)` | The fields module's server. Each frame asks it for its dispatches, draws and bounds. Optional: without it there's no field. |
| `SetViewSize(windows, width, height)` | The windows `CreateFrame` fills, and their size (the cameras' aspect). Any time. |
| `SetBackground(color)` / `GetBackground` | What every window clears to, in sRGB 0..1 as a colour picker gives it |
| `SetGridVisible(visible)` / `GetGridVisible` | The editor grid: the ground (XZ) in perspective, the plane facing the camera in ortho. On by default. A manifest without a `grid` pipeline leaves it out, with one stats warning. |

### Entities

| Member | Does |
|---|---|
| `CreateScene(path, use_mesh, lights, cameras)` | Every entity and light goes, then the glTF becomes entity 0: one asset in the renderer, with its clips. `lights` / `cameras` import the file's. `use_mesh` asks for mesh shading for its static geometry. No geometry is fine (an empty path, nothing drawable, or a file that fails to load), and a failed load is logged and listed in the stats warnings, not a failure. |
| `ImportEntity(path, use_mesh, lights, entity)` | One more file, at the origin, its clips playing. A file that won't load adds nothing. |
| `RemoveEntity(entity)` | Its asset leaves the renderer. Lights it brought stay: they're world lights. |
| `SetEntityVisible(entity, visible)` | |
| `SetEntityTransform(entity, t, r, s)` | Where the whole entity sits. Everything it draws moves with it from the next frame, and so does the shadow casters' box. |
| `GetEntities(ids, paths, translations, rotations, scales)` | In id order |
| `GetModel(entity, model)` | An entity's Model: its clips and nodes |
| `PickEntity(x, y, entity)` | The model under a point of window 0, through the view there, as the last frame drew it. `EDIT_NO_ENTITY` when nothing's hit. |

### World lights

| Member | Does |
|---|---|
| `AddLight(light, t, r, id)` | A world light: type, color, intensity (glTF units: lux for the sun, candela for point and spot), range, cones. The placement says where it is. It shines down its local −Z. |
| `SetLight(id, light, t, r)`, `RemoveLight(id)`, `SetLightVisible(id, visible)` | Each change rebuilds the scene's lights |
| `GetLight(id, light, t, r, entity)` | `entity` is the one it was imported with, or `UINT32_MAX` if the UI placed it |
| `GetLightIds(ids)` | |

### Per frame

| Member | Does |
|---|---|
| `Update(dt)` | Before `CreateFrame`: every entity's animation, world matrices and joint palettes, then the held camera keys (View) |
| `CreateFrame(seconds)` | After `Update`: every window's cameras, every entity's transforms and bones, the lights, the field's dispatches and draws, to the renderer in one `SubmitFrame` |

### Edit mode

| Member | Does |
|---|---|
| `SetEditEntity(entity)` | The model in edit mode. It stops playing and rests in its rest pose, and its vertices and edges are drawn over it from the next frame. `EDIT_NO_ENTITY` leaves edit mode, and the model plays what it played before, from the start. |
| `GetEditEntity(entity, points, edges)`, `GetEditClips(clips)` | |
| `SetEditMode(mode)` | Vertex, edge or face |
| `EditPick(x, y, extend, hit)` | A click: the nearest visible element. `extend` toggles it, otherwise it replaces the selection, and a miss clears it. |
| `EditBoxSelect(x0, y0, x1, y1, extend, selected)` | A box drag, through the view it started in |
| `EditSelectAll(select)`, `GetEditSelection(mode, selected)` | |
| `EditGrabMove(x, y, axis, delta)`, `EditGrabEnd(confirm)` | The selection follows the cursor, free or along one world axis |
| `EditGizmoHover(x, y, handle)`, `EditGizmoPress(x, y, handle)` | The gizmo at the selection. A press starts a grab driven by `EditGrabMove` / `EditGrabEnd`. |
| `GetEditGrab(grabbing, modified)` | |
| `EditUndo(done)`, `EditRedo(done)`, `GetEditHistory(undo, redo)` | |
| `CommitEdits(written, errors)` | Every model with an edit its file doesn't hold yet has its `.glb` rewritten. Other entities on the same file take the edit too. |

### Object mode and the gizmo

| Member | Does |
|---|---|
| `SetOutlineEntity(entity)` | The model drawn with the selection outline from the next frame |
| `SetGizmoMode(mode)`, `GetGizmo(mode, hot)` | Translate, rotate or scale, for both modes |
| `SetObjectGizmo(shown, world)` | The active entity's gizmo, at its world matrix: its pivot, and its own axes for a scale |
| `ObjectGizmoHover`, `ObjectGizmoPress`, `ObjectGizmoDrag(x, y, world, changed)`, `ObjectGizmoEnd` | World draws it and answers the drag. What moves is the caller's. |

### Peers and stats

| Member | Does |
|---|---|
| `GetView(view)`, `GetLighting(lighting)` | |
| `GetSceneStats(stats)` | Every entity's counts added up, the lights, the warnings |
| `WriteFrameStats(stats)` | The scene's part of the frame stats: active camera, draw counts, playing clips. Timings belong to whoever runs the loop. |

## See also

[Ir77World](/scene/runtime/world) · [IGraph](/scene/interfaces/graph) · [IModel](/scene/interfaces/model) · [IEdit](/scene/interfaces/edit) · [Server](/scene/server)
