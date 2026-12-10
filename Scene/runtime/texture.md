# Ir77Texture

Implements [IIr77Texture](/scene/interfaces/texture). Decodes the file's textures.

| | |
|---|---|
| Header | `Scene/runtime/Ir77Texture.hpp` |
| Created by | Model |

## Data

`m_textures`, one `Ir77TextureImage` per glTF texture: width, height, `srgb`, the RGBA8 pixels, and `encoded`, the original PNG or JPEG bytes.

## LoadTexturesFromAsset

1. Every texture used as base color or emissive by any material is marked `srgb`. The rest are linear.
2. Decoding is split over `min(hardware_concurrency, texture count)` worker threads. Each worker touches only its own `m_textures[t]`.
3. Per texture: its image's bytes out of the asset (buffer view, or embedded/external data), then `stbi_load_from_memory` to 4 channels.
4. A texture that fails to decode is logged and left empty.

::: warning
The class keeps `encoded` "for saving back into .ir77 without re-encoding", but nothing reads it: there's no getter on the interface, and commits go through [Flatten](/scene/flatten), which copies images from the source file.
:::

## See also

[IIr77Texture](/scene/interfaces/texture) · [Ir77Material](/scene/runtime/material)
