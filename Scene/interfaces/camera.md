# IIr77Camera

The file's cameras. It stores each camera's parameters, not a finished matrix, so the projection is rebuilt every frame with the window's real aspect ratio.

| | |
|---|---|
| Header | `Scene/interface/IIr77Camera.hpp` |
| GUID | `GUIDIIr77Camera` |
| Implemented by | [Ir77Camera](/scene/runtime/camera) |
| Owned by | Model. View reads it. |

## Members

| Member | Does |
|---|---|
| `AddCamera(camera, world_transform)` | One camera node: perspective (`yfov`) or orthographic (`xmag`, `ymag`), near and far, and its world transform |
| `GetCameraCount(count)` | |
| `BuildCamera(index, aspect, fallback_far, camera)` | An `Ir77PVCamera` for this frame at `aspect`. `fallback_far` is used when the file gives no far plane. |

## See also

[Ir77Camera](/scene/runtime/camera) · [IView](/scene/interfaces/view)
