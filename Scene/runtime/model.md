# Ir77Model

Implements [IIr77Model](/scene/interfaces/model). One loaded `.glb`: its six components, node tree, playback, world matrices and joint palettes. CPU only.

| | |
|---|---|
| Header | `Scene/runtime/Ir77Model.hpp` |
| Created by | World, one per entity |

## Data

| Member | Holds |
|---|---|
| `m_meshes`, `m_cameras`, `m_lights`, `m_materials`, `m_textures`, `m_animations` | The components, made fresh by every `ParseAsset` |
| `m_asset` | The parsed `fastgltf::Asset` |
| `m_nodes`, `m_order` | The node tree, and its order with parents before children |
| `m_rest_*` | Per node rest TRS |
| `m_pose_*` | Per node pose TRS, after sampling |
| `m_skins` | Joint lists and inverse bind matrices |
| `m_bones`, `m_bone_count` | Every skinned node's palette, back to back |
| `m_players` | What's playing, in start order |
| `m_pose_dirty` | Nodes hold an animated pose that a pass with no players must reset |
| `m_root` | `SetRootTransform` |
| `m_mesh_instance_count`, `m_bone_bases` | Walk and `WritePackedBones` scratch |

## ParseAsset

1. Fresh, empty components. An empty path, or a file that fails below, leaves an empty scene rather than half of the last one.
2. fastgltf parses with `LoadExternalBuffers`, `LoadExternalImages`, `GenerateMeshIndices` (non-indexed primitives get 0..n−1) and `DecomposeNodeMatrices` (matrix nodes become TRS). A file that *requires* an unsupported extension fails.
3. The node walk from each scene root: rest TRS, parent, cameras and lights added at their world transforms, mesh instances added (`AddMeshInstance`) and each mesh marked used.
4. Every used mesh goes into Mesh (`AddMesh`), then `PopulateMeshRanges`.
5. Each mesh node gets its `models[]` slot.
6. Skins: joint lists and inverse binds (identity when the accessor is absent). One palette per skinned mesh node, packed back to back.
7. Materials, textures and animations load from the asset.

## Update

```
AdvanceAnimation(dt)   players' times move (negative speed plays backwards); looping clips wrap, others hold the last frame
                       pose = rest, then each player's Sample in start order
UpdateWorld()          m_order: world = parent world * TRS (roots: m_root * TRS)
UpdateBones()          per skinned node: world(joint) * inverse_bind
```

With no players and `m_pose_dirty` set, the pose is reset to rest once.

## See also

[IIr77Model](/scene/interfaces/model) · [Ir77Mesh](/scene/runtime/mesh) · [Ir77Animation](/scene/runtime/animation) · [Ir77World](/scene/runtime/world)
