# IIr77Texture

The file's textures, decoded: one entry per glTF texture, at the same index as `asset.textures`, so material texture indices map straight through.

| | |
|---|---|
| Header | `Scene/interface/IIr77Texture.hpp` |
| GUID | `GUIDIIr77Texture` |
| Implemented by | [Ir77Texture](/scene/runtime/texture) |
| Owned by | Model |

## Members

| Member | Does |
|---|---|
| `LoadTexturesFromAsset(asset)` | Decodes every texture to RGBA8 |
| `GetTextureCount(count)` | |
| `GetTexture(index, width, height, srgb, rgba)` | One texture: its size, whether it's color data, and its tightly packed RGBA8 pixels |

`srgb` is decided by use: a texture referenced as base color or emissive is color data, and everything else is linear data.

## See also

[Ir77Texture](/scene/runtime/texture) · [IMaterial](/scene/interfaces/material)
