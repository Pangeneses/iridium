# Skinning

Free functions in `Scene/runtime/Ir77Skinning.hpp`: the CPU copy of the sum `skinned.vert` makes. [Edit](/scene/runtime/edit) uses them to pose skinned vertices for the cage and to take a grab back into the bind pose. [World](/scene/runtime/world) uses them to pick.

| Function | Returns |
|---|---|
| `Ir77SkinMatrix(vertex, bones, base)` | Σ weight × `bones[base + joint]` over the vertex's four joints |
| `Ir77SkinPosition(vertex, bones, base)` | The position through that matrix, in the instance's space |

`bones` is the asset's palettes back to back (`Model::WriteBoneMatrices`). `base` is where this instance's palette starts.

## Rules

- A zero weight is skipped.
- A joint past the end of `bones` counts as no joint.
- No joints at all gives the identity, so the vertex stays where the file put it.
- The result is before the instance's `models[]` matrix.

## See also

[Ir77Model](/scene/runtime/model) · [Ir77Edit](/scene/runtime/edit) · [PeregrineV World](/peregrinev/runtime/world)
