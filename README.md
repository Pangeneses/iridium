# Iridium

**A scientific computing engine for Linux, written in C++20.** It has a Vulkan renderer, a Chromium Embedded Framework (CEF) overlay running an Angular front end, OpenCL compute, and a late-bound module runtime that ties them together.

Iridium is the engine behind the [Pangeneses](https://pangeneses.com) platform. The long-term goal is one workstation for simulation, CAD and numerical work: solvers (CFD, FEA), a math suite, and HPC and cloud thin clients. Those all sit on the modules in this repository.

📖 **Documentation:** [ir77docs.pangeneses.com](https://ir77docs.pangeneses.com)

---

## What runs today

| Module | Folder | What it does |
|---|---|---|
| **Ir77RT** | `Ir77RT/` | The runtime: 128-bit GUID identity, COM-style `QueryInterface`, a return system where every call reports a condition, typed VARs and operands, and stacks of operations patched to code and run asynchronously by a server module |
| **Iridium** | `Iridium/` | The host executable: reads `iridium.json`, starts each module's server, routes messages between them, opens projects, and launches MongoDB and Sapphire |
| **PeregrineV** | `PeregrineV/` | The Vulkan renderer: bindless resources, GPU culling, mesh shading, compute skinning, ray-traced shadows, multi-window, runtime shader compilation |
| **Windows** | `Windows/` | The CEF overlay: windowless Chromium composited over the viewport, with input routing and a JavaScript ↔ C++ message bridge |
| **Scene** | `Scene/` | The scene module: a glTF scene graph, entities, animation, lights and cameras, a mesh edit mode with undo, the transform gizmo, and glTF flattening and rewriting |
| **Fields** | `Fields/` | GPU visualisation: user-written GLSL programs compiled at runtime, drawn as surfaces, particle clouds or isosurfaces |
| **Compute** | `Compute/` | OpenCL compute: programs that declare their buffers, kernels and host script in comment directives, from a generic executor (Hartree-Fock, Poisson, Schrödinger and more ship as built-ins) |
| **TBasic** | `TBasic/` | An example late-bound server: twelve business-data operand types (dates, times, hex, IDs, text) loaded at runtime through Ir77RT |

The front ends live in their own repositories. **Aurum**, the 3D scene editor, is an Angular app inside the overlay. **Sapphire** is the Fastify + MongoDB store behind it.

### Planned

`Tensor/` (AVX2 and AVX-512 math), `HPC/`, `Encode/`, `EnscribeV/`, `MemDrive/` and `Health/` are placeholders or early work, and aren't part of the build yet.

---

## Architecture

```
            ┌──────────────────────────── Iridium (host) ────────────────────────────┐
            │  config · project folders · module router · mongod / Sapphire launch   │
            └──────┬───────────┬────────────┬────────────┬────────────┬──────────────┘
                   │           │            │            │            │
              ┌────▼───┐  ┌────▼─────┐  ┌───▼───┐   ┌────▼───┐   ┌────▼────┐
              │Windows │  │PeregrineV│  │ Scene │   │ Fields │   │ Compute │
              │ (CEF)  │  │ (Vulkan) │  │       │   │        │   │(OpenCL) │
              └────┬───┘  └────▲─────┘  └───┬───┘   └───┬────┘   └────┬────┘
   Angular UI ◀────┘           └────────────┴───────────┘             │
   (Aurum, Fields,               direct links: frames, draws          │
    Compute panels)                                                   ▼
                                                          <project>/data/*.json
        everything rests on Ir77RT: identity, returns, operands, stacks, dispatch
```

- **Every module has one server**, `<module>/server/Ir77Server.hpp`. Commands travel between servers as JSON over the host's router, with a pipe address per module (`"scene"`, `"fields"`, `"compute"`, …).
- **Direct links carry only what can't be JSON.** For example, Scene builds each frame and hands it to PeregrineV, and Fields hands its draws to Scene's frame.
- **The UI is a web app.** Angular runs in the CEF overlay and talks to the engine through a `cefQuery` bridge, while the 3D views draw underneath.
- **Late binding:** a server module can be loaded by name at runtime. It hands back an `IIr77Dispatch`, publishes its operations as metadata, and runs stacks of operations on its own worker. See [Late Binding](https://ir77docs.pangeneses.com/ir77rt/binding).

---

## Building

### Requirements

- Linux (x86-64)
- CMake **4.2.3** or newer
- A C++20 compiler with `__int128` (Clang 18 is what it's built with)
- Vulkan SDK with Vulkan 1.3, and a GPU with descriptor indexing (mesh shading and ray queries are used when present)
- SDL3
- A CEF binary distribution in `~/workspace/cef`, with `libcef_dll_wrapper` built into `build/`
- An OpenCL 1.2 driver with double precision, for Compute. The headers and ICD loader are fetched if the SDK isn't installed.
- MongoDB and Node.js, for projects and the Sapphire store

CMake fetches these itself: VulkanMemoryAllocator, glm, meshoptimizer, simdjson and fastgltf.

### Build

```bash
git clone https://github.com/pangeneses/iridium.git
cd iridium
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

TBasic builds on its own, as a shared library (`libIr77TBasic.so`) that a client loads at runtime:

```bash
cmake -S TBasic -B TBasic/build
cmake --build TBasic/build -j
```

`TBasic/example/main.cpp` is a client that loads it, builds operands and stacks, and prints each operation's return.

### Run

```bash
./build/Iridium/Ir77
```

`iridium.json`, next to the executable, holds this machine's settings: the projects folder, the start-up project, the shader root, the front end's URL and so on. Every setting has a default, so Iridium runs without the file, and command-line options override it.

---

## Repository layout

```
Ir77RT/        runtime: interfaces, RT classes, dictionaries, types
Iridium/       host executable and configuration
PeregrineV/    Vulkan renderer
Windows/       CEF overlay
Scene/         scene graph, edit mode, glTF flatten
Fields/        runtime GLSL visualisation
Compute/       OpenCL program executor
TBasic/        example late-bound server and client
Shaders/       GLSL sources, pipeline manifest, built-in Fields and Compute programs
Projects/      sample project folders
Tensor/ …      planned modules (not built)
```

Every module follows the same shape:

```
<Module>/
  interface/    IIr77*.hpp     pure-virtual contracts
  runtime/      Ir77*.hpp      implementations
  dictionary/   IDI*.hpp       GUIDs and the dictionaries that index them
  types/        Ir77Types.hpp  module-wide types and constants
  services/                    non-enlisted helpers
  server/       Ir77Server.hpp the module's switchboard
```

---

## Conventions

| Prefix | Meaning | Example |
|---|---|---|
| `IIr77` | Interface | `IIr77Stack` |
| `Ir77` | Implementation | `Ir77Stack` |
| `IDIIr77` / `IDIr77` | Interface / class dictionary | `IDIIr77Scene` |
| `GUIDIIr77` / `GUIDIr77` | Interface / class or condition GUID | `GUIDIr77OperationSucceeded` |
| `NSIr77` | Namespace | `NSIr77Scene` |

- Clients hold interface pointers only.
- Every call from `IIr77Enlisted` up returns an `IIr77Return` instead of throwing.
- Below the module boundary, modules use ordinary C++.

---

## Status

Iridium is under active development by a single developer. APIs change without notice, and the build targets one Linux workstation setup. Expect rough edges outside it.

---

**Pangeneses** · [pangeneses.com](https://pangeneses.com) · [Documentation](https://ir77docs.pangeneses.com)
