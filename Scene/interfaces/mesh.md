# IIr77Mesh

Every triangle primitive of every glTF mesh the file uses, stacked into two streams (static and skinned), with ranges, instances and materials.

| | |
|---|---|
| Header | `Scene/interface/IIr77Mesh.hpp` |
| GUID | `GUIDIIr77Mesh` |
| Implemented by | [Ir77Mesh](/scene/runtime/mesh) |
| Owned by | Model |

## Building it (Model, while parsing)

```
AddMeshInstance (while walking the nodes) -> AddMesh (per used mesh) -> PopulateMeshRanges
```

| Member | Does |
|---|---|
| `AddMeshInstance(mesh, world_transform)` | One node's instance of a mesh |
| `AddMesh(asset, index)` | One glTF mesh's primitives into the streams |
| `PopulateMeshRanges()` | Lays out the ranges and their instances |

## Reading it

| Member | Returns |
|---|---|
| `GetVertexBuffer`, `GetIndexBuffer` | The static stream (`Ir77PVVertex`, `uint32`) |
| `GetSkinnedVertexBuffer`, `GetSkinnedIndexBuffer` | The skinned stream (`Ir77PVVertexSkinned`) |
| `GetMeshRanges`, `GetSkinnedMeshRanges` | One `Ir77MeshRange` per primitive, laid out as a `VkDrawIndexedIndirectCommand` |
| `GetRangeMaterials`, `GetSkinnedRangeMaterials` | The glTF material index per range |
| `GetInstanceBuffer` | Instance world matrices |
| `GetMeshFirstInstance(mesh, first)` | A mesh's first instance slot |
| `GetBounds(min, max)` | The whole file's bounds |
| `GetVertexOrigins(skinned, ranges, origins)` | Where every vertex came from in the file. Per range: its glTF mesh, primitive and that primitive's vertex count. Per vertex: its file vertex within the primitive. A commit uses this. |

## Editing it

| Member | Does |
|---|---|
| `UpdateVertices(vertices)` | An edit: every vertex's position, normal and tangent, in `GetVertexBuffer`'s order and count. UVs stay. |
| `UpdateSkinnedVertices(vertices)` | The same for the skinned stream. UVs, joints and weights stay. |

## See also

[Ir77Mesh](/scene/runtime/mesh) · [IModel](/scene/interfaces/model) · [IEdit](/scene/interfaces/edit)
