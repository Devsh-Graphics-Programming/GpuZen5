# Solid angle visualizer

Shows the chapter's OBB sampler on one box and one shading point: the box's silhouette, the spherical pyramid fitted around it, and the samples inside. Useful for debugging the sampler and comparing it with triangle and bilinear samplers on the same box.

## Run

Build the `solid_angle_visualizer` target (see the [top-level README](../../README.md)) and run `build/bin/solid_angle_visualizer.exe`.

## What's on screen

- Main view: the box, a disk at the shading point, and one ray per sample. Green rays hit the box, red ones missed it, which means the sampler produced a bad direction.
- Projected Solid Angle View: the shading point's hemisphere projected onto a disk, with the silhouette, the sampled region, and the samples.
- Result Data, with Debug Visualization on: silhouette vertices and sampler internals read back from the GPU.

## Controls

The camera works like the path tracer's: hold the left mouse button to look, `W`/`A`/`S`/`D` and `E`/`Q` to move, `I`/`J`/`K`/`L` to turn, `Home` to reset. `T`/`R`/`G` switch the gizmo between move, rotate, and scale, and `End` resets the box.

Editor window:

- Sampling Mode: the Pyramid modes are the chapter's method, with different fits (Caliper) and inner samplers. The rest are what it's compared against.
- Gizmo target: the box or the shading point.
- Sample Count: up to 512 per frame. Frame seeding draws new samples every frame.
- Debug Visualization: waits for the GPU every frame, so the frame rate drops.
- Camera: handedness, projection, field of view, clip planes, and speeds. "Enable view manipulate" shows the view cube.

## Benchmark

Run Benchmark times every sampling mode on the GPU, including build-only modes, and logs ps/sample, GSamples/s, and total time. Benchmark Sample Count sets the samples per GPU thread. The window freezes while it runs.

## Known defects

- OBB Face Direct gives samples below the shading point's horizon a pdf of 0, so it's biased for boxes that cross the horizon. It's a reference sampler, not the chapter's method.
