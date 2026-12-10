# IIr77Lighting

The scene's lights and shadows: unit conversion, and the shadow casters over the scene's bounds (and the field's). It fills the frame, and never sees the renderer.

| | |
|---|---|
| Header | `Scene/interface/IIr77Lighting.hpp` |
| GUID | `GUIDIIr77Lighting` |
| Implemented by | [Ir77Lighting](/scene/runtime/lighting) |
| Owned by | World |

## Lifetime

```
SetBounds -> CreateLights -> [SetFieldBounds] -> per frame: WriteFrame(frame)
```

## Members

| Member | Does |
|---|---|
| `SetBounds(low, high)` | The scene's bounds. The sun's shadow box covers them. Rebuilds the casters. |
| `SetFieldBounds(active, low, high)` | What else the shadow box must cover: the field, while it's up. `active = false` drops it. Rebuilds the casters. |
| `CreateLights(lights)` | The lights, once per change: glTF units → engine units, a default sun when there are none, capped at the Lights capacity (64), then the shadow casters for the current bounds |
| `GetLights(lights)` | The lights after conversion, each with its shadow tile, for the stats |
| `GetShadowCount(count)` | Shadow-casting lights = atlas tiles = shadow draws per stream |
| `WriteFrame(frame)` | The frame's lights (each with its shadow tile) and shadow matrices (index = tile) |

## See also

[Ir77Lighting](/scene/runtime/lighting) · [ILight](/scene/interfaces/light) · [IWorld](/scene/interfaces/world)
