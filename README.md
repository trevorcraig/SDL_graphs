# SDL_graphs 📈

A lightweight, C-based graphing library for **SDL3**, designed to bring the simplicity and aesthetics of **Matplotlib** to low-level systems programming.
![Example Graph Output](docs/BasicWindow.png)
---

## 🚀 Key Features

* **Proportional Layouts**: Graphs automatically scale and adjust when the window is resized.
* **Matplotlib Aesthetics**: Clean gray backgrounds, customizable grid lines, and classic axis padding.
* **Multiple Plot Types**: 
    * `plot()`: For continuous line graphs.
    * `scatter()`: For discrete data points with customizable markers.
* **Deep Customization**:
    * Adjust line thickness and styles (Solid, Dashed, Dotted).
    * Automatic axis scaling and numerical labeling.
    * Built-in Legend support with auto-labeling.
    * Axis titles (`xlabel`, `ylabel`) and main figure titles.

### 🖥️ Interactive Toolbar (Inspector)
![Tool Bar Support](docs/ToolBarSupport.png)
* **Live Styling**: Change line weight, color, and styles (Dashed/Dotted) in real-time.
* **Line Navigator**: Use the `<` and `>` arrows to switch focus between multiple data series on a single plot.
* **Global Controls**: Toggle grids and figure-wide settings.
* **Instant Export**: Save your finalized figure to PNG with one click.
---




## Build from source

Install CMake 3.24 or newer, a C/C++ toolchain, and Git. The first configure needs internet access. CMake fetches and builds SDL 3.4.12 and SDL_ttf 3.2.2 with FreeType. On Linux, install the platform development packages needed by SDL for your desktop's windowing backend. [SDL Linux build dependencies](https://github.com/libsdl-org/SDL/blob/release-3.4.12/docs/README-linux.md)

```sh
cmake -S . -B build-release -DCMAKE_BUILD_TYPE=Release
cmake --build build-release --config Release --parallel
```

If you use MinGW on Windows, add `-G "MinGW Makefiles"` to the configure command. Run `demo_simple` from the build directory or its `Release` subdirectory, depending on the generator. The default font is embedded. You can still override it with a `PTC55F.ttf` file in the working directory.

Use `-DSDL_GRAPHS_BUILD_EXAMPLES=OFF` for a library-only build. If you already have SDL development packages, configure with `-DSDL_GRAPHS_USE_SYSTEM_SDL=ON`. This uses CMake's `find_package` to locate SDL 3.4.0 or newer and SDL_ttf 3.2.2 or newer. Pass their install prefixes through `CMAKE_PREFIX_PATH` if needed. Shared SDL packages require their runtime libraries when you run an application.

The bundled text renderer uses FreeType. Applications that need HarfBuzz shaping or SVG emoji can use a system SDL_ttf build with those features enabled.

## Use the library in a CMake project

Extract a binary release ZIP that matches your operating system, architecture, and compiler ABI, or install your own build to a prefix.

```sh
cmake --install build-release --config Release --prefix ./sdl-graphs-sdk
```

Link the installed CMake target in your project's `CMakeLists.txt`.

```cmake
find_package(sdl_graphs 0.1 CONFIG REQUIRED)
add_executable(my_plot main.c)
target_link_libraries(my_plot PRIVATE sdl_graphs::sdl_graphs)
```

```sh
cmake -S . -B build -DCMAKE_PREFIX_PATH=/path/to/sdl-graphs-sdk
cmake --build build --config Release
```

When using a source checkout via `add_subdirectory`, use the same target and omit the `find_package` call. Examples are off by default when included as a subproject.

## Build a release ZIP

Use the default bundled build in Release configuration, then run CPack.

```sh
cpack --config build-release/CPackConfig.cmake -C Release -B build-release
```

The ZIP includes the static libraries, headers, CMake package files, licenses, and any enabled demos. The bundled package and demos need no separate SDL installation or font file. Applications still use the operating system's graphics and runtime libraries. Keep the supplied license notices with redistributed builds.

Portions of the bundled build are copyright © 2023 The FreeType Project (www.freetype.org). All rights reserved.

## Live 2D plots

Run `demo_live` to see a generated signal sampled about every 100 ms. The example keeps the latest 100 samples, so the plot scrolls as older samples drop out. [Live example](examples/live.c)

1. Register a series once with `plot()` or `scatter()`. You can start with zero samples.
2. Call `show_live(fig, update, context)`. The callback has the signature `void update(Figure* fig, void* context)` and runs on the SDL main thread before each redraw. Keep it short so the window stays responsive.
3. When data changes, call `update_series_data(ax, series_idx, x, y, count)` from the callback. It replaces the points in an existing 2D series, preserves its style and label, and recalculates the axes bounds across all series in that subplot. Pass a count of zero to clear the series. The function returns `false` for invalid arguments.

The caller owns the arrays and must keep them valid while the series references them. Like `show()`, `show_live()` blocks and destroys the figure when its window closes.

## Equation slider

Run `demo_equation_slider` and drag **Coefficient a** in the **Graph Controls** window. The slider moves `a` from 0.5 to 3.0 in `y = sin(a * x)`. The example uses `show_live()` to read the slider and calls `update_series_data()` when the coefficient changes. [Equation slider example](examples/equation_slider.c)

## 📚 Function Reference

### Figure & Layout Management
Functions for initializing the window context and ensuring the plot remains responsive to window resizing.

| Function | Description |
| :--- | :--- |
| `subplots(title, w, h, num_axes)` | Initializes a `Figure` with a resizable SDL window, renderer, and specify number of `Axes`. |
| `update_layout(fig, w, h)` | Recalculates margins and axes sizes. Call this whenever an `SDL_EVENT_WINDOW_RESIZED` event occurs. |
| `show(fig)` | Enters the main event loop, manages an attached toolbar, and destroys the figure when the window closes. |



---

### Plotting Data
The core functions for injecting data into your visualization.

#### `plot(ax, x, y, count, color)`
Adds a line series to the specified axes.
* **ax**: Pointer to the target `Axes`.
* **x/y**: Arrays of floats. (Note: The library stores pointers; do not free data while rendering).
* **count**: Number of points in the arrays.
* **color**: `SDL_Color` for the line.

#### `scatter(ax, x, y, count, color, size)`
Adds a point-based series (markers).
* **size**: The diameter of the marker in pixels.

---

### Aesthetics & Customization
Tailor the metadata and visual style of your graph.

#### **Labels & Titles**
These functions define the text metadata. They store pointers to your strings for efficiency.

* `set_title(ax, title)`: Sets the main heading at the top center.
* `set_xlabel(ax, label)`: Sets the horizontal axis description (appears below the axis).
* `set_ylabel(ax, label)`: Sets the vertical axis description (appears left of the axis).
* `set_label(ax, index, name)`: Sets the name for a specific data series for use in the legend (max 31 chars).



#### **Styling Toggles**
* `set_grid(ax, enabled)`: Toggles the background grid. Requires Alpha Blending enabled on the renderer.
* `set_legend(ax, enabled)`: Toggles the series information box.
* `set_linestyle(ax, index, style)`: Changes a series stroke pattern.
    * Options: `STYLE_SOLID`, `STYLE_DASHED`, `STYLE_DOTTED`.



---

### Advanced Geometry (Internal Utilities)
These functions handle the heavy lifting of the rendering pipeline.

* **`render_axes(renderer, font, ax)`**
    The main internal draw call. It handles the coordinate transformation from data-space to pixel-space and renders all layers.
* **`RenderThickLine(renderer, x1, y1, x2, y2, thickness)`**
    Uses `SDL_RenderGeometry` to create a rectangle from two triangles, allowing for lines wider than 1 pixel.
* **`DrawDashedThickLine(renderer, x1, y1, x2, y2, thickness, style)`**
    Combines trigonometric stepping with geometric rendering to create patterned lines with custom thickness.



---

### Quick Start Example
```c
#include "sdl_graphs.h"
#include <SDL3/SDL_main.h>

int main(int argc, char *argv[]) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        return 1;
    }
    if (!TTF_Init()) {
        SDL_Quit();
        return 1;
    }

    Figure *fig = subplots("Live Telemetry", 800, 600, 1);
    if (fig) {
        float time[] = {0, 1, 2, 3};
        float voltage[] = {3.2f, 3.4f, 3.3f, 3.5f};
        set_xlabel(fig->axes, "Time (s)");
        set_ylabel(fig->axes, "Voltage (V)");
        set_grid(fig->axes, true);
        plot(fig->axes, time, voltage, 4, (SDL_Color){50, 150, 255, 255});
        show(fig);
    }

    TTF_Quit();
    SDL_Quit();
    return 0;
}
```


## 🛠️ Adding a Toolbar
Integrating the control panel is as simple as:
```c
Figure* fig = subplots("Experiment 1", 800, 600, 1);
fig->toolbar = create_toolbar(fig); // That's it!
show(fig);

```
