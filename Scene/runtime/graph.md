# Ir77Graph

Implements [IIr77Graph](/scene/interfaces/graph). The scene graph's working copy, kept in step with World.

| | |
|---|---|
| Header | `Scene/runtime/Ir77Graph.hpp` |
| Created by | The scene server |

## Data

| Member | Holds |
|---|---|
| `m_world` | Where model and light entities put their runtime side |
| `m_entities` | `std::map<std::string, Ir77GraphEntity>` by id |
| `m_random` | `std::mt19937_64`, seeded from `std::random_device` |

## How it works

- **Ids** are 64 random bits as 16 lower-case hex digits. A taken id is retried. A loaded entity keeps the id it brings.
- **Add** makes the runtime side: a model calls `World::ImportEntity`, a light calls `World::AddLight`. The runtime id is stored on the entity.
- **Remove** collects the subtree and removes children first, so World never holds an orphan.
- **Move** walks up from the new parent and refuses if it meets the entity itself. `order` 0 appends after the new siblings.
- **Set** keeps `id`, `kind` and `parent`, takes the rest, and pushes a light's settings or a model's composed transform to World.
- **World(id)** multiplies transforms from the root down. Every entity's transform is in its parent's space, and World receives the composed result.
- **Shown(id)** is true only when the entity and every parent are visible. Visibility changes are pushed to World the same way.
- **Ordered** sorts parents before children, siblings by `order`. A dump writes it and a load replays it.

## See also

[IIr77Graph](/scene/interfaces/graph) · [Types: the scene graph](/scene/types#the-scene-graph) · [Server: entities](/scene/server#entities)
