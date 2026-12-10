# Ir77Gizmo

Implements [IIr77Gizmo](/scene/interfaces/gizmo). The transform gizmo, shared by edit and object mode.

| | |
|---|---|
| Header | `Scene/runtime/Ir77Gizmo.hpp` |
| Created by | World, which hands it to Edit |
| Pipeline | `"edit.gizmo"` |

## Data

| Member | Holds |
|---|---|
| `m_renderer` | PeregrineV's server |
| `m_mode` | Translate, rotate or scale |
| `m_hot` | The lit handle, `GIZMO_NONE` for none |
| `m_drag` | `Ir77GizmoDrag`: handle, mode, the press's pivot and basis, its ray, and on screen the pivot, cursor and handle axis |
| `m_pipeline`, `m_missing` | The `edit.gizmo` pipeline, and whether its absence was already reported |

## How it works

- **Size** is fixed on screen: `GIZMO_FRACTION × w / |proj[1][1]|`, where `w` is the pivot's clip-space w.
- **Picking**: each handle is a segment on screen. `HandleAt` takes the one passing nearest the cursor, within `GIZMO_PICK_PIXELS`.
- **The drag** is measured against the placement stored at the press, so the result is one matrix from the start, not a sum of steps.
- **Output**: translate gives a translation. Rotate gives `T(c) · R · T(−c)` about the pivot `c`, and nothing while the cursor is within a pixel of the centre. Scale gives `T(c) · B · S · Bᵀ · T(−c)`, along the placement's axes `B`.
- **Ownership**: it never touches what it moves. Edit applies the matrix to the selection. Object mode returns it to the caller through `ObjectGizmoDrag`.
- **Drawing**: one draw per window, after everything else. Its push constants carry the placement in `model`, the mode in `user[4]` and the lit handle in `user[5]`.

## See also

[IIr77Gizmo](/scene/interfaces/gizmo) · [Ir77Edit](/scene/runtime/edit) · [Types: gizmo](/scene/types#the-gizmo)
