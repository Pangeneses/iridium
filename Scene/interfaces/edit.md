# IIr77Edit

Edit mode. It holds the model's edit mesh (vertices once, their edges and faces), built when the model goes into edit mode, and the selection on it. It draws the cage over the model: selected faces tinted, then edges, then vertex points. The draws place the cage through the model's `models[]` slots, so it follows the model wherever it moves.

| | |
|---|---|
| Header | `Scene/interface/IIr77Edit.hpp` |
| GUID | `GUIDIIr77Edit` |
| Implemented by | [Ir77Edit](/scene/runtime/edit) |
| Owned by | World |

## Lifetime

```
SetRenderer -> CreateCage(meshes, materials, asset, instance_base, bones, bone_bases)
  -> [SetMode / Pick / BoxSelect / SelectAll, BeginGrab -> MoveGrab ... -> EndGrab, Undo / Redo]
  -> per frame: AppendDraws -> ReleaseCage
```

## Members

### Setup

| Member | Does |
|---|---|
| `SetRenderer(peregrine)` | The cage's storage buffers and draws go through it |
| `SetGizmo(gizmo)` | World's gizmo, shared with object mode. Edit mode places it at the selection's median, with world axes. |
| `CreateCage(meshes, materials, asset, instance_base, bones, bone_bases)` | The model's triangles → the edit mesh, uploaded as the cage. Nothing is selected, and the mode is vertex. `asset` is its renderer asset (what an edit updates). `instance_base` is the asset's first `models[]` slot. Skinned geometry is posed by `bones` from `bone_bases`, which is the rest pose, since a model in edit mode plays nothing. `materials` lets BLEND faces not hide the vertices behind them from a pick. It replaces any cage before. |
| `ReleaseCage()` | No cage, no edit mesh. The buffers go back once the frames in flight are done with them. |

### Selecting

| Member | Does |
|---|---|
| `SetMode(mode)` | What a click selects. The selection stays: it's vertices in every mode. |
| `Pick(view, transforms, extend, hit)` | A click: the nearest visible vertex, edge or face under the cursor, by the mode. `transforms` are the model's instances this frame. |
| `BoxSelect(view, a, b, transforms, extend, selected)` | Every visible element in the box: vertices inside it, edges with both ends inside, faces whose centre is inside |
| `SelectAll(select)`, `GetSelection(mode, selected)` | |

### Grabbing

| Member | Does |
|---|---|
| `BeginGrab(view, transforms, grabbing)` | A grab of the selection from the cursor's ray. It slides on the plane facing the camera, through the selection's centre. Nothing selected: `grabbing = false`. |
| `MoveGrab(view, axis, delta)` | The selection moves on the plane, or along one world axis through its centre. The model, its normals around the move, and the cage follow at once. |
| `EndGrab(confirm)` | `confirm`: the move stays and goes into the model's mesh. Otherwise everything goes back. |
| `GetGrab(grabbing, modified)` | `modified`: a confirmed edit since the cage was built |

### History

| Member | Does |
|---|---|
| `Undo(done)`, `Redo(done)` | The last confirmed edit back or again: positions and normals as they were. It cancels a grab first. |
| `GetHistory(undo, redo)` | How many steps each way |
| `MarkSaved()` | The model's file now holds every confirmed edit, so it's not modified until the next one |

### The gizmo

| Member | Does |
|---|---|
| `SetGizmoMode(mode)`, `GetGizmo(mode, hot)` | A transform under way is put back first |
| `HoverGizmo(view, transforms, handle)`, `ClearGizmoHot()` | |
| `PressGizmo(view, transforms, handle)` | A press on a handle starts a transform of the selection: a grab that moves along the axis, turns about it, or sizes along it. The centre moves on the view plane, or sizes evenly. |
| `AppendGizmo(window, transforms, items)` | The gizmo's draw, on top of everything. Nothing selected, or no `edit.gizmo` pipeline, means nothing. |

### Drawing

| Member | Does |
|---|---|
| `AppendDraws(window, items)` | The cage's draws: selected faces, edges, then points (vertex mode). No cage, or no edit pipelines in the manifest, means nothing. |
| `GetCageCounts(points, edges)` | |

## See also

[Ir77Edit](/scene/runtime/edit) · [IGizmo](/scene/interfaces/gizmo) · [Server: edit](/scene/server#edit) · [Types: edit mode](/scene/types#edit-mode)
