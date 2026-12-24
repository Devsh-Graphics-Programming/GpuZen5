# Path tracer

Renders a Mitsuba scene and picks NEE lights with a stochastic light tree. This is the renderer behind the chapter's results. You can switch between OBB Solid Angle Rejection Sampling ("OBB silhouette" in the UI) and per-triangle leaves, between the light tree and an alias table, and between megakernel and wavefront, then compare noise and frame time.

Needs a GPU with Vulkan ray tracing, ray tracing position fetch, and invocation reordering (SER).

## Run

Build the `pathtracer` target (see the [top-level README](../../README.md)) and run `build/bin/pathtracer.exe`. It loads `mitsuba/ditt/render_1080p_smalllights.xml`, the office at 1080p with 39 random small meshes and the lamp shades turned into lights. `--scene=render_720p.xml` loads the office with its original lights.

| Argument | Effect |
| --- | --- |
| `--scene=<file>` | Load another scene from `mitsuba/ditt/`, e.g. `--scene=render_2160p.xml`. |
| `--benchmark` | Run the [benchmark](#benchmark) without a window, then exit. |
| `--headless` | Render the startup test sessions without a window, then exit. Saves nothing, so it's mostly for profiling. |

Output files go to the working directory, which is `demos/pathtracer` when started from Visual Studio.

## Controls

Hold the left mouse button to look around. `W`/`A`/`S`/`D` move, `E`/`Q` go up and down, `I`/`J`/`K`/`L` turn, and `Home` goes back to the scene's camera.

## UI

Scene window:

- Sensors: double-click one to render from it. Save Current View stores the camera, and the View buttons go back to it.
- Light sampler: OBB silhouette, or one tree leaf per emissive triangle sampled by area (uniform), solid angle (Arvo), or projected solid angle. Switching rebuilds the tree.
- Tree / Alias: how a light gets picked. The alias table only knows each light's power.
- Path architecture: megakernel or wavefront.
- MIS mode: Both is the full path tracer. BxDF only converges to the same image with more noise. NEE only stops after the first hit, so it's direct lighting only.
- Density: share of meshes that emit, only used with `NBL_RANDOM_EMITTER_SELECTION` set to 1.

Session window: render mode (Previs, Beauty, Debug), Benchmark Current Session (runs from the current camera), Dump Beauty (EXR) to `dumps/`, plus spp, path depth, crop, and clip settings.

## Benchmark

Every setup renders for one second: each light sampler with tree and alias selection, NEE only and Both, megakernel and wavefront (wavefront runs Both only), plus BxDF only. Timings print to the log and get saved to `benchmarks/<scene>_scenelights_d35_s<sensor>_<date>_<time>/` as `bench.json`, along with one EXR per setup under `<light sampler>/<MIS mode>/` for comparing error offline, e.g. with FLIP.

`--baseline`, `--focus`, and the other [benchmark options](../sampler_benchmarks/README.md#command-line-options) work here too.

## Viewing results

`scripts/bench_viewer.py` lists the benchmark runs, scores each setup against a reference with FLIP and relative MSE, and shows every render next to its error maps.

> **Disclaimer:** the viewer is a vibe-coded tool. It works for the runs behind the chapter, but it isn't polished or thoroughly tested, so expect rough edges.

```
pip install -r demos/pathtracer/scripts/requirements.txt
python demos/pathtracer/scripts/bench_viewer.py [benchmarks folder]
```

It needs Python 3.10 or newer with tkinter (on Linux, install `python3-tk`). Without a folder it opens `./benchmarks`, then `build/bin/benchmarks`, then `demos/pathtracer/benchmarks`, whichever exists first.

A run in `<prefix>_<date>_<time>` is scored against `<prefix>_reference` in the same folder. To render one, set `NBL_BENCH_SPP_SWEEP` to `2`, rebuild, and run `--benchmark`. It renders the OBB light tree at 16384 spp for each of `NBL_BENCH_REFERENCE_SEEDS` seeds (1 by default), so it takes a while. `3` adds a BxDF only reference; without it, BxDF only is scored against the Both one. Without any reference the viewer still shows renders and timings, and scores each setup against the others.

In the viewer, the wheel zooms, dragging pans, and double-click fits. Left and Right flip between a render and its reference, N shows it denoised, G goes back to the previous setup, and F marks fireflies. Right-click opens the EXR or the run folder. Notes typed for a setup are saved to `notes.json` in its run folder.

## Build settings

These live in `include/renderer/shaders/pt_config.hlsl`. Rebuild after changing one.

| Setting | Default | Effect |
| --- | --- | --- |
| `NBL_BENCH_BUDGET_MS` | `1000` | Time per benchmark setup, in ms. |
| `NBL_BENCH_SPP_SWEEP` | `0` | `1` renders the light tree at fixed spp from 1 to 16384, for error-vs-time plots. `2` and `3` render the reference images for it. |
| `NBL_BENCH_MAX_PATH_DEPTH` | `35` | Benchmark path depth. `0` uses the UI value. |
| `NBL_RANDOM_EMITTER_SELECTION` | `0` | `1` makes random meshes emit, at the UI's Density. |
| `NBL_PT_SKY_LIGHT` | `0` | `1` adds a sky and sun for rays that miss. |
| `NBL_LIGHTCUT_TREE_ARITY` | `4` | Children per tree node: 2, 4, or 8. |
| `NBL_NEE_LIGHT_CANDIDATES_TREE_OBB`, `_TREE_TRI`, `_ALIAS` | `2` | Lights drawn per NEE sample before one is picked. |
| `NBL_NEE_STATS` | `0` | `1` shows NEE stats in the Scene window. Slows rendering, so keep it off for benchmarks. |

## Known defects

- Emitter radiance is random, not taken from the scene file.
- Materials aren't loaded yet. Every surface is the same diffuse material with one color.
- Benchmark Current Session freezes the window until it's done.
