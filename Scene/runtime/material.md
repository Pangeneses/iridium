# Ir77Material

Implements [IIr77Material](/scene/interfaces/material). One entry per glTF material, at the same index as `asset.materials` and as the material index on each mesh range.

| | |
|---|---|
| Header | `Scene/runtime/Ir77Material.hpp` |
| Created by | Model |

## Data

`m_materials`, a vector of:

| Field | Holds |
|---|---|
| `constants` | `Ir77PVMaterialConstants`: base color, metallic, roughness, emissive, alpha cutoff, and so on |
| `textures` | `std::array<uint32_t, 5>`: albedo, normal, ORM, emissive, AO. `NO_TEXTURE` (`UINT32_MAX`) where unused. Texture index = [Ir77Texture](/scene/runtime/texture) index. |
| `double_sided` | |
| `blend` | `alphaMode: BLEND`. Drawn in the Transparent pass, sorted back to front. |

World copies each entry into the asset bundle. PeregrineV builds the GPU rows.

::: warning
The header comment says the constants sit at "set 2 binding 0" and that the texture slots follow set 2's binding order. PeregrineV's materials are now rows in one material table buffer, read by index, not a per-material set.
:::

## See also

[IIr77Material](/scene/interfaces/material) · [Ir77Texture](/scene/runtime/texture)
