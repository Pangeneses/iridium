# Ir77View

Implements [IIr77View](/scene/interfaces/view). One camera per view, and the controls for the focused one.

| | |
|---|---|
| Header | `Scene/runtime/Ir77View.hpp` |
| Created by | World |

## Data

| Member | Holds |
|---|---|
| `m_cameras` | The file's cameras: Model's component |
| `m_camera_count` | A view whose index equals this uses its controlled camera |
| `m_views` | `std::array<Ir77ViewCamera, MAX_VIEWS>`. View 0 is the main camera. |
| `m_areas` | The layout, fractions of the window. Starts as one full area. |
| `m_active` | The view the controls drive |
| `m_bounds_min`, `m_bounds_max` | The scene bounds |

Each `Ir77ViewCamera` holds its camera index, `fly`, `ortho`, target, position, distance, yaw, pitch, speed, held move, last frame's `view` (where a takeover starts from), and `fov` (60° to start).

## How a camera is built

- **File camera**: `Camera::BuildCamera` at the area's aspect. Its `fallback_far` is `max(100, radius × 20)`, from the scene's bounding sphere.
- **Controlled camera**: an orbit or fly view matrix. Near and far hug the scene's bounds.
- **Reversed-Z** for all of them: PeregrineV's main pass clears depth to 0 and keeps the greater.
- **The lens carries over.** After each build, `fov` is read back from the projection, so taking control from a file camera keeps its lens. An orthographic build keeps the previous one.

## Controls

| Input | Effect |
|---|---|
| `SetCameraMove` | Held, applied each `Update`, scaled by the speed factor and the scene's size |
| `SetCameraLook` | Fly turns. Orbit swings around the target. |
| `SetCameraZoom` | Orbit distance × 1.1<sup>−delta</sup>, never under 0.01, and the ortho box with it |
| `SetCameraMode` | Orbit and fly start from the current view, so switching never jumps |
| `SetCameraView` | Turns the orbit camera to top, front or side |

`ResetViews` puts every view back: one area, view 0 focused, each camera where it starts. Views 1/2/3 start orthographic looking down top, front and side.

## See also

[IIr77View](/scene/interfaces/view) · [Ir77Camera](/scene/runtime/camera)
