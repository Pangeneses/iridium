# IIr77Material

Scene-side materials: glTF PBR factors and texture indices, one entry per glTF material, at the same index as `asset.materials`.

| | |
|---|---|
| Header | `Scene/interface/IIr77Material.hpp` |
| GUID | `GUIDIIr77Material` |
| Implemented by | [Ir77Material](/scene/runtime/material) |
| Owned by | Model |

## Members

| Member | Does |
|---|---|
| `LoadMaterialsFromAsset(asset)` | Every material in the file |
| `GetMaterialCount(count)` | |
| `GetMaterial(index, constants, textures, double_sided)` | `Ir77PVMaterialConstants`, plus the glTF texture index for each slot (albedo, normal, ORM, emissive, AO), `UINT32_MAX` where unused |
| `GetMaterialBlend(index, blend)` | True when the material is `alphaMode: BLEND` |

World turns these into the asset bundle's `Ir77PVAssetMaterial`s, and PeregrineV makes the GPU rows.

::: warning
The header comment says the GPU copy is made by `Ir77PVAsset::UploadMaterials`. That class no longer exists: assets go through PeregrineV's `World::LoadAsset`.
:::

## See also

[Ir77Material](/scene/runtime/material) · [ITexture](/scene/interfaces/texture) · [PeregrineV IPVMaterial](/peregrinev/interfaces/material)
