# Ir77Animation

Implements [IIr77Animation](/scene/interfaces/animation). The file's clips, sampled into a pose.

| | |
|---|---|
| Header | `Scene/runtime/Ir77Animation.hpp` |
| Created by | Model |

## Data

`m_clips`, one per glTF animation: name, duration, and tracks. Each track has a target node, a path (translation, rotation or scale), key times, values (`vec4`: xyz for T and S, xyzw for R) and an interpolation.

## Interpolation

| Mode | Sampling |
|---|---|
| `Step` | The key at or before the time |
| `Linear` | Lerp for T and S. Shortest-path slerp for R. |
| `CubicSpline` | Three values per key (in-tangent, value, out-tangent). Hermite between keys, with tangents scaled by the key spacing. R is normalized after. |

Times before the first key take the first value, after the last key the last value.

## Sample

Writes each track of the clip into the pose arrays at its node. Slots no track drives are left as they were, which is how [Model](/scene/runtime/model) layers clips on the rest pose.

::: warning
Morph-weight channels (path `weights`) are loaded but skipped: there are no morph targets yet.
:::

## See also

[IIr77Animation](/scene/interfaces/animation) · [Ir77Model](/scene/runtime/model)
