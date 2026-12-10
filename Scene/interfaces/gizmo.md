# IIr77Gizmo

The transform gizmo: translate arrows, rotate rings or scale boxes, drawn on top of everything at a fixed size on screen. It knows nothing of what it moves. A **placement** comes in: a matrix whose columns are its axes (unit length) and whose translation is its pivot. A world matrix about the pivot comes out of a drag. Edit mode places it at the selection's median, and object mode at the active entity.

| | |
|---|---|
| Header | `Scene/interface/IIr77Gizmo.hpp` |
| GUID | `GUIDIIr77Gizmo` |
| Implemented by | [Ir77Gizmo](/scene/runtime/gizmo) |
| Owned by | World, shared with Edit |

## Lifetime

```
SetRenderer -> [SetMode, Hover / Press -> Drag ... -> End] -> per frame: Append
```

## Members

| Member | Does |
|---|---|
| `SetRenderer(peregrine)` | The draw goes through it |
| `SetMode(mode)` | Translate, rotate or scale. A drag under way is ended first, and its owner puts back what it moved. |
| `GetMode(mode, hot)` | `hot`: the handle lit, hovered or held through a drag. `GIZMO_NONE` for none. |
| `HandleAt(view, placement, handle)` | The handle whose segment passes nearest the cursor, within `GIZMO_PICK_PIXELS` |
| `Hover(view, placement, handle)`, `ClearHot()` | The handle under the cursor lights up |
| `Press(view, placement, handle)` | A press on a handle starts a drag. `GIZMO_NONE` means no handle there, and nothing starts. |
| `Drag(view, world, changed)` | The drag as one world matrix about the press's pivot (below). `changed`: it isn't the identity. With no drag, it's the identity. |
| `End()` | The drag is over. What it moved is its owner's to keep or put back. |
| `GetDrag(dragging, handle)` | |
| `Append(window, placement, items)` | The gizmo's draw for one window, on top of everything. No `edit.gizmo` pipeline means nothing. |

## What a drag gives

| Mode | Axis handle | Centre handle |
|---|---|---|
| Translate | Along the axis: the point on the line through the pivot nearest the cursor's ray | On the plane facing the camera |
| Rotate | About the axis, by the angle the cursor has swept around the pivot on screen | none |
| Scale | Along the axis, by how far the cursor has gone along it on screen against where it started | Evenly |

## See also

[Ir77Gizmo](/scene/runtime/gizmo) · [IEdit](/scene/interfaces/edit) · [Server: gizmo](/scene/server#gizmo)
