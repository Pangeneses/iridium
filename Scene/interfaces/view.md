# IIr77View

The cameras, one per view. Each view uses either one of the file's cameras or its own controlled orbit / fly / ortho camera (index == camera count). The camera controls drive the focused view.

| | |
|---|---|
| Header | `Scene/interface/IIr77View.hpp` |
| GUID | `GUIDIIr77View` |
| Implemented by | [Ir77View](/scene/runtime/view) |
| Owned by | World. The UI reaches it through the `camera.*` ops. |

## Lifetime

```
SetCameras -> SetBounds -> per frame: Update(dt) -> WriteCameras(aspect)
```

## Members

### Scene and frame

| Member | Does |
|---|---|
| `SetCameras(cameras)` | The file's cameras. View 0 starts on the file's first camera when there is one. |
| `SetBounds(low, high)` | The scene's bounds: what the controlled cameras frame and their near/far planes hug. It puts every view back where it starts. |
| `Update(dt)` | Applies the held keys, every view |
| `WriteCameras(aspect, cameras, areas)` | One camera per view, and where each draws. Each camera is built for its area's aspect. |
| `GetCameraState(index, controlled)` | For the frame stats: the focused view's camera |

### Layout

| Member | Does |
|---|---|
| `SetViewLayout(areas)` | Where each view draws: 1 to `MAX_VIEWS` areas, x, y, width, height as fractions of the window. View 0 is the main camera, and views 1/2/3 start orthographic looking down top/front/side. Until this is called, view 0 fills the window. |
| `FocusView(view)` | The view the camera controls drive: the one under the mouse |
| `ResetViews()` | Every view back to how it starts: one view filling the window, focused, each camera where it starts (an app switch) |

### The focused view

| Member | Does |
|---|---|
| `SetCameraMove(move)` | Held keys: right, up, forward in −1..1, applied every `Update` until set back to 0 |
| `SetCameraLook(dx, dy)` | A mouse drag in pixels: turns the fly camera, or swings the orbit camera |
| `SetCameraZoom(delta)` | Wheel steps: orbit distance (and the ortho box with it), 10% per step |
| `SetCameraSpeed(factor)` | Multiplies the move speed |
| `SetCameraMode(mode)` | `"orbit"` / `"fly"` start from the current view, so switching never jumps. `"ortho"` is orbit with an orthographic lens. `"file"` is the file's first camera. |
| `SetCameraView(view)` | `"top"` (down −Y), `"front"` (down −Z), `"side"` (down −X): turns the orbit camera around its target |
| `SelectCamera(index)` | `index ==` camera count means the controlled camera |
| `NextCamera()` | The next file camera, then the controlled camera, then around again (F2) |
| `ResetCamera()` | The controlled camera back where this view starts |

## See also

[Ir77View](/scene/runtime/view) · [ICamera](/scene/interfaces/camera) · [Server: camera](/scene/server#camera)
