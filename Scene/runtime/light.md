# Ir77Light

Implements [IIr77Light](/scene/interfaces/light). The file's `KHR_lights_punctual` lights.

| | |
|---|---|
| Header | `Scene/runtime/Ir77Light.hpp` |
| Created by | Model |

## How it works

`AddLight` makes one `Ir77PVLight` per light node:

| Field | From |
|---|---|
| type | 0 directional, 1 point, 2 spot |
| color, intensity | The file. Intensity stays in glTF units: [Lighting](/scene/runtime/lighting) converts it. |
| range | The file, 0 when absent |
| cones | Inner and outer angles for a spot |
| position | The world transform's translation |
| direction | The node's −Z through the world transform |

`GetLightsBuffer` returns them all.

::: warning
`Ir77Light.hpp` has no header comment, unlike every other class in the module.
:::

## See also

[IIr77Light](/scene/interfaces/light) · [Ir77Lighting](/scene/runtime/lighting)
