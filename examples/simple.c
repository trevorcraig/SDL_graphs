#include "sdl_graphs.h"
#include <SDL3/SDL_main.h>

int main(int argc, char* argv[]) {
    if (!SDL_Init(SDL_INIT_VIDEO) || !TTF_Init()) {
        return -1;
    }

    // Create a 1x1 plot
    Figure* fig = subplots("Quick Start Demo", 800, 600, 1);
    
    float x[] = {1, 2, 3, 4, 5};
    float y[] = {10, 20, 15, 25, 30};

    // Add data
    plot(&fig->axes[0], x, y, 5, (SDL_Color){50, 150, 255, 255});
    set_title(&fig->axes[0], "Growth Over Time");

    // Launch the window (blocks until closed)
    show(fig);

    TTF_Quit();
    SDL_Quit();
    return 0;
}