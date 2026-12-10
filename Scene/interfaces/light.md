# IIr77Light

The file's lights (`KHR_lights_punctual`), as `Ir77PVLight`s placed where the file puts them.

| | |
|---|---|
| Header | `Scene/interface/IIr77Light.hpp` |
| GUID | `GUIDIIr77Light` |
| Implemented by | [Ir77Light](/scene/runtime/light) |
| Owned by | Model |

## Members

| Member | Does |
|---|---|
| `AddLight(light, world_transform)` | One light node: type, color, intensity (still in glTF units), range, cones, and its position and direction from the node's world transform |
| `GetLightsBuffer(lights)` | Every light |

The file's lights only reach the scene when the import asks for them (`lights`). They become **world lights**, copies placed where the file had them, which don't follow the entity afterwards. [Lighting](/scene/interfaces/lighting) converts the units.

## See also

[Ir77Light](/scene/runtime/light) · [ILighting](/scene/interfaces/lighting) · [IWorld: world lights](/scene/interfaces/world#world-lights)
