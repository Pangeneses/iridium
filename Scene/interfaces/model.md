# IIr77Model

One loaded model: the glTF and its live node tree, with its components, clip playback (the pose), world matrices and joint palettes. CPU only.

| | |
|---|---|
| Header | `Scene/interface/IIr77Model.hpp` |
| GUID | `GUIDIIr77Model` |
| Implemented by | [Ir77Model](/scene/runtime/model) |
| Owned by | World: one per entity |

## Lifetime

```
ParseAsset -> [Play* / Stop*] -> per frame: Update(dt) -> WriteInstanceTransforms / WritePackedBones
```

## Members

### Loading

| Member | Does |
|---|---|
| `ParseAsset(path)` | Parses the file into its components and node tree. An empty path is an empty scene: no geometry, nodes or clips. The default sun, the field and the cameras still run. |

### Playback

| Member | Does |
|---|---|
| `PlayAnimation(clip, loop, speed)` / by `name` | Starts a clip from the beginning, alongside whatever else is playing. A clip already playing restarts with the new settings. `loop` wraps at the end, otherwise it holds the last frame. Clips are sampled in the order they were started, so where two drive the same node, the later one wins. The name is the glTF animation name (the Blender action name). |
| `PlayAllAnimations(loop, speed)` | Every clip at once, which a "Mode: Actions" export of several animated objects needs |
| `StopAnimation(clip)` / by `name` | The nodes it drove go back to rest on the next `Update` |
| `StopAllAnimations()` | Everything back to the rest pose |

### Placing

| Member | Does |
|---|---|
| `SetRootTransform(root)` | Where the whole file sits, above its root nodes, so everything it draws moves with it |
| `SetNodeTransform(node, t, r, s)` | One node's rest TRS, in its parent's space. A clip that drives the node still overrides the channels it animates. |
| `GetNodeCount(count)`, `GetNode(node, name, parent, t, r, s)` | `parent` `UINT32_MAX` means a root |

### Per frame

| Member | Does |
|---|---|
| `Update(dt)` | Advances animation, rebuilds every world matrix, then every joint palette |
| `WriteInstanceTransforms(models)` | Mesh-node world matrices into their `models[]` slots |
| `WriteBoneMatrices(bones)` | Every skinned node's joint palette, back to back |
| `WriteInstanceBoneBases(bases, instance_count)` | Per `models[]` slot, where that instance's palette starts (0 if unskinned) |
| `WritePackedBones(instance_count, packed)` | `bone_base[BONE_BASE_SLOTS]` then every palette: the layout `skinned.vert` reads at set 0 binding 4. Bases past `BONE_BASE_SLOTS` and palettes past `BONE_CAPACITY` are cut. |

### Components and stats

| Member | Returns |
|---|---|
| `GetMeshes`, `GetCameras`, `GetLights`, `GetMaterials`, `GetTextures`, `GetAnimations` | The component objects |
| `GetAssetCounts(nodes, meshes, materials, textures, cameras, skins, bones, clips)` | Counts from the file |
| `GetPlayerCount(count)`, `GetPlayer(index, clip, time, duration, speed, loop)` | The clips playing now |

## See also

[Ir77Model](/scene/runtime/model) · [IAnimation](/scene/interfaces/animation) · [IMesh](/scene/interfaces/mesh) · [IWorld](/scene/interfaces/world)
