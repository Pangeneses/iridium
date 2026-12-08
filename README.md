# Iridium

Iridium is Pangeneses' own 3D engine and creative platform: a native desktop application written from the ground up in C++, with a Vulkan renderer and a web-style interface running in an embedded Chromium browser over the 3D scene.

It is home to a growing set of apps:

- **Aurum** — a 3D editor for building and arranging scenes.
- **Fields** — turns mathematical functions into live 3D visualizations.
- **Compute** — runs scientific simulations whose results Fields can display.

## Documentation

**[ir77docs.pangeneses.com](https://ir77docs.pangeneses.com)**

The documentation covers the engine and **Ir77RT**, the C++ runtime every module is built on:

- [Ir77RT](https://ir77docs.pangeneses.com/ir77rt/) — identity, returns, operands, operations, stacks, patches, and dispatch
- [Servers](https://ir77docs.pangeneses.com/servers/) — writing a server, writing a host, and TBasic, the example server

## Ir77RT at a glance

- **Enlisted objects** — every object carries four 128-bit identities, a lifetime, and interfaces handed out on demand.
- **Returns** — every call returns a typed result carrying who produced it, a message and the time.
- **Operands and layouts** — values live in typed slots, checked on every write against each operand type's declared layout.
- **Stacks** — work runs as stacks of operations with a lifecycle, stopping at the first failure and keeping each operation's result.
- **Servers as modules** — servers are loaded by name at run time and handed out through a dispatch interface.

## Repository

| Folder    | Contents                                              |
| --------- | ----------------------------------------------------- |
| `Ir77RT`  | the framework runtime: interfaces, runtime, dictionaries |
| `TBasic`  | the example server, built as a loadable module        |
| `Iridium` | the application                                       |
