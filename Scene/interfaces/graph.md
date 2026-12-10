# IIr77Graph

The scene graph's working copy: every entity by its id (`Ir77GraphEntity`). Every change lands on World at once, so what's drawn is always the graph. A failure fills `error` with the message the op answers with.

| | |
|---|---|
| Header | `Scene/interface/IIr77Graph.hpp` |
| GUID | `GUIDIIr77Graph` |
| Implemented by | [Ir77Graph](/scene/runtime/graph) |
| Owned by | The scene server |

## Lifetime

```
SetWorld -> Add / Remove / Move / Set -> Get / Ordered / FindModel / World / Shown -> Clear (a new scene)
```

## Members

| Member | Does |
|---|---|
| `SetWorld(world)` | Where a model or light entity puts its runtime side |
| `Clear()` | Empty. The server calls it with `scene.create`, and World's runtime ids start over. |
| `Add(entity, path, use_mesh, id, error)` | A new entity. A model loads `path` (the server resolved it), and a light becomes a world light. `order` 0 means after its siblings. `id` is made here unless the entity brings one: a load keeps its ids. |
| `Remove(id, error)` | It and everything under it, children first |
| `Move(id, parent, order, error)` | `parent` `''` means the scene root. `order` 0 means after the new siblings. Never under itself. |
| `Set(changed, error)` | Core and payload from `changed`. `id`, `kind` and `parent` stay (`Move` re-parents). A light's settings go to its world light. |
| `Get(id, entity)` | A copy. Not there: `Ir77NotConfigured`. |
| `Ordered(ordered)` | Every entity, parents before children, siblings in order: what a dump writes and a load replays. Valid until the graph changes. |
| `FindModel(runtime, id)` | The model entity behind a World entity, or `''` |
| `World(id, world)` | Where it sits in the world: its parents' transforms, then its own |
| `Shown(id, shown)` | Shown only when it and every parent are |

## See also

[Ir77Graph](/scene/runtime/graph) · [Types: the scene graph](/scene/types#the-scene-graph) · [Server: entities](/scene/server#entities)
