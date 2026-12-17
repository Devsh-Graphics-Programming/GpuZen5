# Sampler benchmarks

Times Nabla's HLSL samplers on the GPU, then tests them on the CPU and GPU. It covers what the chapter compares (spherical rectangles and triangles, plain and projected, the OBB pyramid, alias tables, cumulative probability tables, and the light tree) plus basic samplers: linear, bilinear, Box-Muller, disk mappings, and hemisphere and sphere sampling.

## Run

Build the `sampler_benchmarks` target (see the [top-level README](../../README.md)) and run `build/bin/sampler_benchmarks.exe` from a terminal. There's no window.

It runs the GPU benchmarks first, about 0.4 s per row, and saves the table to `SamplerBench.json`. Then it runs the sampler, property, and geometry tests. Failures are logged as errors, each sampler test also writes them to its own log (e.g. `SphericalRectangleTestLog.txt`), and the exit code is -1 if any test failed.

## Benchmark table

Rows are named `<group> > <sampler> > <workload>`, e.g. `SphShapes > OBBWithFallback > 1:16`. `1:1` builds the sampler and draws one sample, `1:16` draws 16 samples per build, and `create-only` only builds it. Times are ps per sample across all GPU threads, so lower is better.

`WithFallback` rows include the area-sampling fallback that small rectangles and triangles switch to. The `SphRectWithFallback` rows also vary what the sampler is built from: a shape and an observer, a precomputed solid angle (`sa,extents`), or a corner position (`r0,extents`). The discrete section compares the packed alias tables (4 B and 8 B entries), cumulative probability tables (comparator, YOLO, and Eytzinger), and the light tree.

The next run loads `SamplerBench.json` as its baseline and shows how each row changed.

## Command-line options

Tests:

| Option | Effect |
| --- | --- |
| `--skip-benchmarks` | Run the tests only. |
| `--test <ids>` | Run only these tests (comma-separated) and skip the benchmarks, e.g. `--test sampler/SphericalRectangle,geometry/SolidAngleAccuracy`. |
| `--failed-out <file>` | Write the failed tests to a JSON file, with their seeds for the seeded tests. |
| `--rerun-failed <file>` | Rerun only the failures in that file. |

Benchmarks:

| Option | Effect |
| --- | --- |
| `--output <path>` | Save the table somewhere other than `SamplerBench.json`. |
| `--baseline [label=]<path>` | Compare against a saved table. Can be repeated. |
| `--no-baseline` | Don't load the previous run. |
| `--focus "<row>"` | Time this row several times and print its comparison with the baseline first. Without a baseline nothing is printed for it, it only goes into the saved table. Can be repeated. |
| `--focus-samples <n>` | Runs per focused row, 3 by default. |
| `--focus-only` | Benchmark only the focused rows. The tests still run. |
| `--no-color` | Print the table without colors. The `NO_COLOR` environment variable does the same. |
| `--help` | Print the benchmark options and exit. |

## Known defects

- `sampler/SphericalRectangleGnomonic` fails its `FarOffCenter` case, a 0.002 sr rectangle seen about 82° off axis. The solid angle is the sum of four angles minus 2π, which is 0.7% off in 32-bit floats at that size, and the rectangle is too oblique for the area fallback. Small oblique rectangles get a slightly wrong pdf, and for tiny ones the solid angle can come out as 0, negative, or NaN. The OBB sampler isn't affected: its rectangles are centered on the pyramid's axis, so small ones take the fallback.
- The CPU tests can use more precision than the GPU, so a tolerance that passes on the CPU can be too tight for the GPU. The demo warns about this.
