#include "sdl_toolbar.h"
#include <SDL3/SDL_main.h>
#include <math.h>
#include <stdio.h>

enum { SAMPLE_COUNT = 256 };

typedef struct {
    float x[SAMPLE_COUNT];
    float y[SAMPLE_COUNT];
    float coefficient;
    char equation[64];
} EquationPlot;

static void update_equation(Figure* fig, void* context) {
    EquationPlot* plot_data = context;
    Toolbar* toolbar = fig->toolbar;
    float coefficient = 0.5f + 2.5f * toolbar->thickness_slider.value;
    if (coefficient == plot_data->coefficient) {
        return;
    }

    plot_data->coefficient = coefficient;
    for (int i = 0; i < SAMPLE_COUNT; i++) {
        plot_data->y[i] = sinf(coefficient * plot_data->x[i]);
    }
    update_series_data(fig->axes, 0, plot_data->x, plot_data->y, SAMPLE_COUNT);
    snprintf(plot_data->equation, sizeof(plot_data->equation), "y = sin(%.2f x)", coefficient);
    set_title(fig->axes, plot_data->equation);
}

int main(int argc, char* argv[]) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return 1;
    }
    if (!TTF_Init()) {
        SDL_Log("TTF_Init failed: %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    Figure* fig = subplots("Equation Slider", 800, 600, 1);
    Toolbar* toolbar = NULL;
    if (fig && fig->window && fig->renderer && fig->font) {
        toolbar = create_toolbar(fig);
    }
    if (!toolbar) {
        SDL_Log("Could not create the equation demo: %s", SDL_GetError());
        destroy_figure(fig);
        TTF_Quit();
        SDL_Quit();
        return 1;
    }
    toolbar->parameter_slider_label = "Coefficient a";
    fig->toolbar = toolbar;

    EquationPlot plot_data = { 0 };
    for (int i = 0; i < SAMPLE_COUNT; i++) {
        plot_data.x[i] = (float)(2.0 * M_PI) * i / (SAMPLE_COUNT - 1);
    }
    plot(fig->axes, plot_data.x, plot_data.y, 0, (SDL_Color){ 50, 115, 215, 255 });
    set_xlabel(fig->axes, "x (radians)");
    set_ylabel(fig->axes, "y");
    set_grid(fig->axes, true);

    show_live(fig, update_equation, &plot_data);
    TTF_Quit();
    SDL_Quit();
    return 0;
}
