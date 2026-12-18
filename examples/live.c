#include "sdl_graphs.h"
#include <SDL3/SDL_main.h>
#include <math.h>
#include <string.h>

enum {
    SAMPLE_INTERVAL_MS = 100,
    HISTORY_SIZE = 100
};

typedef struct {
    float time[HISTORY_SIZE];
    float value[HISTORY_SIZE];
    int count;
    Uint64 start_time;
    Uint64 next_sample_time;
} LiveHistory;

static void update_signal(Figure* fig, void* context) {
    LiveHistory* history = context;
    Uint64 now = SDL_GetTicks();
    if (now < history->next_sample_time) {
        return;
    }
    history->next_sample_time = now + SAMPLE_INTERVAL_MS;

    if (history->count == HISTORY_SIZE) {
        memmove(history->time, history->time + 1, (HISTORY_SIZE - 1) * sizeof(float));
        memmove(history->value, history->value + 1, (HISTORY_SIZE - 1) * sizeof(float));
        history->count--;
    }

    float elapsed = (float)(now - history->start_time) / 1000.0f;
    int index = history->count++;
    history->time[index] = elapsed;
    history->value[index] = sinf(2.0f * elapsed) + 0.25f * sinf(7.0f * elapsed);
    update_series_data(fig->axes, 0, history->time, history->value, history->count);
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

    Figure* fig = subplots("Live Signal", 800, 600, 1);
    if (!fig || !fig->window || !fig->renderer || !fig->font) {
        SDL_Log("Could not create the live plot: %s", SDL_GetError());
        destroy_figure(fig);
        TTF_Quit();
        SDL_Quit();
        return 1;
    }

    LiveHistory history = { .start_time = SDL_GetTicks() };
    plot(fig->axes, history.time, history.value, 0, (SDL_Color){ 50, 115, 215, 255 });
    set_xlabel(fig->axes, "Elapsed time (s)");
    set_ylabel(fig->axes, "Amplitude");
    set_grid(fig->axes, true);

    show_live(fig, update_signal, &history);
    TTF_Quit();
    SDL_Quit();
    return 0;
}
