# MasterEngine

A DirectX 12 rendering engine and a set of progressive graphics exercises, built
on top of Microsoft's *DirectX-Graphics-Samples* "EngineDX" template. The engine
is split into small, reusable modules (device, resources, camera, samplers,
shader descriptors, debug draw, ImGui) and comes with a texture-viewer demo plus
five self-contained exercises that go from "clear the screen" to rendering a
glTF model with an interactive transform gizmo.

Github repository link: https://github.com/CarrotCake002/MasterEngine

## Features

- **Modular D3D12 engine**
  - `ModuleD3D12` — device, swap chain, command queues/lists, fences, resize and fullscreen.
  - `ModuleResources` — upload/default buffers, texture loading (DDS/HDR/TGA/WIC via DirectXTex), mipmap generation.
  - `ModuleCamera` — Unity-like camera: right-click free-look + WASD, Alt+left-click orbit, wheel zoom.
  - `ModuleSamplers` / `ModuleShaderDescriptors` — sampler states and shader-visible descriptor heaps.
  - `DebugDrawPass` — debug lines, grid and axis triad.
  - `ImGuiPass` — ImGui overlay (docking).
- **glTF model loading** (`BasicModel` / `BasicMesh` / `BasicMaterial` with tinygltf).
- **Texture Viewer** (default app) — loads `dog.dds` onto a fullscreen quad with camera controls,
  grid/axis toggles, sampler selection, mipmap filtering, a framerate graph and CPU/GPU info.
- **Five exercises** (see below), selectable from the command line.

### Exercises

| Arg | Exercise | What it does |
|-----|----------|--------------|
| `1` | Exercise 1 | Clears the back buffer to red. |
| `2` | Exercise 2 | Draws a triangle from a vertex buffer with a root signature and PSO. |
| `3` | Exercise 3 | Draws a triangle with an MVP matrix plus a debug-draw grid and axis. |
| `4` | Exercise 4 | Textured `dog.dds` quad with a sampler selector and ImGui options. |
| `5` | Exercise 5 | Loads the Duck glTF model and manipulates it with an ImGuizmo transform gizmo. |
| *(none)* | Texture Viewer | The default demo (see above). |

## Requirements

- Windows 10/11 with a DirectX 12-capable GPU.
- Visual Studio 2022 (Desktop development with C++ workload).
- A D3D12 feature level 12_0 device.

Dependencies are vendored under `3rdParty/` (DirectXTex, imgui-docking, ImGuizmo,
tinygltf) plus the `WinPixEventRuntime` NuGet package, so no manual dependency setup
is needed.

## Building

1. Open `Engine.sln` in Visual Studio 2022.
2. Select **x64** and **Release** (Debug also works).
3. Build → **Build Solution**.

The Release post-build step copies the `Game/Assets` tree next to the executable,
so the Release build is self-contained.

## Running

The app loads its assets (textures and models) by relative path, so it must run
with the **`Game/` folder as the working directory** unless you use the Release
build, which already has the assets copied beside the exe.

```
# exercise 1..5
Engine.exe 1
Engine.exe 5

# default: Texture Viewer
Engine.exe
```

`--auto-close-seconds N` closes the window after N seconds (used by headless tests).

### Camera controls

- **Right mouse button** — free-look (mouse) + move with **WASD** (Q/E for up/down).
- **Alt + left mouse button** — orbit around the focus target.
- **Mouse wheel** — zoom.
- **F** — focus the camera on the origin.
- **Shift** — 2.5× movement/zoom speed.

## Project layout

```
Source/                 engine + exercises (the Visual Studio solution lives here)
  Engine.sln
  Module*.cpp/.h        engine modules
  Exercises/            the five exercises and their HLSL shaders
  TextureViewer.*       the default texture-viewer demo
  3rdParty/             vendored dependencies
Game/                   runtime assets (textures, models) and the PIX runtime DLL
```
