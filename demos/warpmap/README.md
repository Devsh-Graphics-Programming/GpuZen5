# Warpmap path tracer

The Warpmap demo lets you compare how a path tracer samples light. You can move an area light, change its shape, or light the scene with an environment map. Watch the noise in shadows and reflections and compare the average frame time in **Path Tracer Controls**.

## Run

On Windows x64, open the packaged `warpmap_demo` folder and run `warpmap_demo.exe`. Keep the `Libraries` folder beside the executable. Wait for **All pipelines ready**.

## Camera and light controls

Drag in the scene with the left mouse button to look around. To edit the light, press a mode key and drag a handle on the light instead.

| Input | Action |
| --- | --- |
| `W` and `S` | Move forward and backward. |
| `A` and `D` | Move left and right. |
| `Home` | Reset the camera. |
| `T` | Move the light. |
| `R` | Rotate a triangle or rectangle light. |
| `G` | Resize the light. A sphere scales uniformly. |
| `End` | Reset the light's position, orientation, and size for the current scene. |
| `H` | Hide or show the controls and light handles. |
| `F12` | Save the scene without the interface as `31_hlslpathtracer_scene_<number>.png`. The log shows the saved path. |

Under **Controls** → **Camera**, adjust **move** and **rotate** to change camera speed. **fov** sets the field of view. **zNear** and **zFar** set the clipping distances.
