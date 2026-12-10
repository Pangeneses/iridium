# Ir77Lighting

Implements [IIr77Lighting](/scene/interfaces/lighting). Converts lights to engine units and builds the shadow casters.

| | |
|---|---|
| Header | `Scene/runtime/Ir77Lighting.hpp` |
| Created by | World |

## Data

| Member | Holds |
|---|---|
| `m_bounds_min`, `m_bounds_max` | The scene's bounds |
| `m_field_active`, `m_field_min`, `m_field_max` | The field's box, while it's up |
| `m_light_list` | The lights after conversion, each with its shadow tile |
| `m_shadow_matrices` | One per tile |

## CreateLights

1. Intensity is divided by **683** (lm/W): glTF lux and candela into the engine's units.
2. No lights at all gives a **default sun**: directional, direction (−0.4, −1, −0.3), intensity 1.
3. The list is capped at **64** (the Lights capacity).
4. The shadow casters are rebuilt.

## Shadow casters

At most **4** tiles.

| Light | Caster |
|---|---|
| The first directional light | `orthoRH_ZO` box around the bounding sphere of the bounds |
| Each spot | `perspectiveRH_ZO` over its outer cone, out to its range, or to the far side of the scene when it has none |
| Point | None |
| Further directionals | None |

Each caster's light gets its tile index in `Ir77PVLight::shadow`, and the rest keep −1. The field's box, while it's up, widens the bounds for every caster, not just the sun. `WriteFrame` copies the lights and the matrices (index = tile) into the frame.

::: warning
Point lights never cast shadows: there's no cube or dual-paraboloid path.
:::

## See also

[IIr77Lighting](/scene/interfaces/lighting) · [Ir77Light](/scene/runtime/light) · [Ir77World](/scene/runtime/world)
