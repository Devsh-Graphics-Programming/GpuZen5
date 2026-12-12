<div align="center">
  <img src="https://github.com/Devsh-Graphics-Programming/Nabla/raw/master/nabla-glow.svg" alt="Nabla" width="200" height="200" />
</div>

<p align="center">
  <a href="https://github.com/Devsh-Graphics-Programming/GpuZen5/actions/workflows/build.yml"><img src="https://github.com/Devsh-Graphics-Programming/GpuZen5/actions/workflows/build.yml/badge.svg" alt="CI" /></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/license-Apache--2.0-blue" alt="License: Apache 2.0" /></a>
  <a href="https://discord.gg/krsBcABm7u"><img src="https://img.shields.io/badge/discord-join-7289DA?logo=discord&amp;logoColor=white" alt="Join our Discord" /></a>
  <img src="https://img.shields.io/badge/Windows-x64-0078D6" alt="Windows x64" />
</p>

# GpuZen5

This repository contains the source code for Nabla's GPU Zen 5 chapters.

## Build

On Windows x64, install Visual Studio 2022 or 2026 with **Desktop development with C++**, CMake 3.30 or newer, and Python 3.

### Configure

Choose one command to run from the repository root. For Ninja, use an x64 Developer PowerShell with Ninja on `PATH`.

| Generator | Configure command |
| --- | --- |
| Visual Studio 2022 | `cmake -S . -B build -G "Visual Studio 17 2022"` |
| Visual Studio 2026 (CMake 4.2+) | `cmake -S . -B build -G "Visual Studio 18 2026"` |
| Ninja Multi-Config | `cmake -S . -B build -G "Ninja Multi-Config"` |

CMake downloads the pinned Nabla SDK and demo assets during configure. Use a separate build directory if you switch generators.

### Compile

In Visual Studio, open `build/GpuZen.sln` (2022) or `build/GpuZen.slnx` (2026). Select **Release** and **x64**, then choose **Build → Build Solution** to build all examples.

To run an example from the solution, right-click its project in **Solution Explorer**, select **Set as Startup Project**, and press **Ctrl+F5**.

From the command line, run the shared build command.

```powershell
cmake --build build --config Release --parallel
```

Executables go in `build/bin`. Add `--target <target>` to the command to build a single example.

## Examples

| Example | CMake target | Description |
| --- | --- | --- |
| [Warpmap LTC demo](demos/warpmap/README.md) | `warpmap_demo` | Compare light-sampling methods with editable area lights and environment lighting. |
| [Path Tracer](demos/pathtracer/README.md) | `pathtracer` | Render a Mitsuba scene with light-tree and OBB sampling. |
| [Solid Angle Visualizer](demos/solid_angle_visualizer/README.md) | `solid_angle_visualizer` | Visualize solid-angle sampling for different shapes. |
| [Sampler Benchmarks](demos/sampler_benchmarks/README.md) | `sampler_benchmarks` | Test and benchmark sampling algorithms. |
| [BxDF Unit Tests](demos/bxdf_unit_tests) | `bxdf_unit_tests` | Test BSDF sampling and evaluation. |
