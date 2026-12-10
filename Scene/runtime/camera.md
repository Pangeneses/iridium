# Ir77Camera

Implements [IIr77Camera](/scene/interfaces/camera). The file's cameras, kept as parameters.

| | |
|---|---|
| Header | `Scene/runtime/Ir77Camera.hpp` |
| Created by | Model |

## Data

| Member | Holds |
|---|---|
| `m_cameras` | Per camera: perspective or orthographic, `yfov` or `ymag`, `znear`, `zfar` (0 when absent: glTF's infinite), and the world transform |

## BuildCamera

1. `zfar` is the file's when it's past `znear`, otherwise `max(fallback_far, znear × 2)`.
2. The projection: `perspectiveRH_ZO(yfov, aspect, …)`, or `orthoRH_ZO` with the half-height `ymag` and a half-width of `ymag × aspect`. The file's `xmag` is ignored, so the window's aspect wins.
3. `proj[1][1] *= -1` for Vulkan's flipped Y.
4. The view is the inverse of the world transform with its scale stripped, so the view keeps unit axes.

View then applies reversed-Z.

::: warning
The header comment refers to `Ir77PVAsset::MakeCamera`, which no longer exists.
:::

## See also

[IIr77Camera](/scene/interfaces/camera) · [Ir77View](/scene/runtime/view)
