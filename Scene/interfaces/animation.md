# IIr77Animation

The file's animation clips, one per glTF animation, at the same index as `asset.animations`. They're read-only after load. `Sample` writes a clip at a time into a pose (per-node local TRS), which the model's world pass turns into world matrices.

| | |
|---|---|
| Header | `Scene/interface/IIr77Animation.hpp` |
| GUID | `GUIDIIr77Animation` |
| Implemented by | [Ir77Animation](/scene/runtime/animation) |
| Owned by | Model |

## Members

| Member | Does |
|---|---|
| `LoadAnimationsFromAsset(asset)` | Every animation in the file |
| `GetClipCount(count)` | |
| `GetClipIndex(name, index)` | By the glTF animation name (the Blender action name) |
| `GetClipName(index, name)` | |
| `GetClipDuration(index, duration)` | Seconds: the last key time across the clip's tracks |
| `Sample(index, time, translations, rotations, scales)` | Writes clip `index` at `time` into the pose arrays, indexed by glTF node. Slots the clip doesn't drive keep what the caller put there. |

Because untouched slots are left alone, the model can fill the pose with rest TRS first, then sample each playing clip on top, in the order they were started.

## See also

[Ir77Animation](/scene/runtime/animation) · [IModel: playback](/scene/interfaces/model#playback)
