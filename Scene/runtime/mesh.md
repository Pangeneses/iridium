# Ir77Mesh

Implements [IIr77Mesh](/scene/interfaces/mesh). Every triangle primitive of every used glTF mesh, stacked into two streams.

| | |
|---|---|
| Header | `Scene/runtime/Ir77Mesh.hpp` |
| Created by | Model |

## Streams

| Stream | Attributes | Becomes | Drawn by |
|---|---|---|---|
| static | position, normal, uv, tangent | `Ir77PVVertex` | The vertex path or mesh shading |
| skinned | the same, plus joints and weights | `Ir77PVVertexSkinned` | Compute skinning, then the posed stream |

A primitive is skinned when it has both `JOINTS_0` and `WEIGHTS_0`.

## Data

| Member | Holds |
|---|---|
| `m_static`, `m_skinned` | One `Ir77MeshStream` each: attribute arrays, indices, ranges, range materials, range vertex counts, ranges per glTF mesh, vertex origins |
| `m_pending_instances` | Instances gathered during the walk, per glTF mesh |
| `m_transforms` | Instance matrices, laid out by `PopulateMeshRanges` |
| `m_bounds_min`, `m_bounds_max` | The file's bounds |

## AddMesh, per primitive

1. The primitive is built on its own first, then appended: generated tangents can split vertices at UV seams.
2. Positions. Each vertex keeps its file vertex, so a split copy still knows where it came from.
3. Normals: the file's, or up when missing or the wrong count.
4. UVs: the file's, or zero.
5. Joints and weights: u8/u16 joints widened to `uint`, normalized u8/u16 weights to float.
6. Indices, local to the primitive (0-based). The range's `vertex_offset` places them in the stream.
7. Tangents: the file's. Otherwise MikkTSpace when a normal map reads them and there are UVs. Otherwise any perpendicular.
8. One `Ir77MeshRange` (laid out as a `VkDrawIndexedIndirectCommand`) and its material index.

## PopulateMeshRanges

Every mesh's instances become one contiguous run in `m_transforms`. Every range of that mesh, in either stream, gets the same `first_instance` and `instance_count`.

## Edits

`UpdateVertices` / `UpdateSkinnedVertices` replace positions, normals and tangents in stream order. UVs, joints and weights stay. `GetVertexOrigins` gives [World](/scene/runtime/world)'s commit the (mesh, primitive, file vertex) for every vertex.

## See also

[IIr77Mesh](/scene/interfaces/mesh) · [Ir77Model](/scene/runtime/model) · [Ir77Edit](/scene/runtime/edit)
