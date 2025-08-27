#define SDL_MAIN_USE_CALLBACKS 1  /* use the callbacks instead of main() */
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <iostream>
#include <string>

#include "interactor.hpp"
#include "solver.hpp"

/* We will use this renderer to draw into this window every frame. */
static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;

solver* solve_machine;
constexpr int FPS = 60;
float seconds_per_update = 2.0f;
int update_tick = FPS * seconds_per_update;

/* This function runs once at startup. */
SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    SDL_SetAppMetadata("Power Boxes", "1.0", "https://codeforces.com/contest/2134/problem/E");
    SDL_SetHint(SDL_HINT_MAIN_CALLBACK_RATE, std::to_string(FPS).c_str());

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!SDL_CreateWindowAndRenderer("Codeforces 2134-E Power Boxes", 1280, 720, SDL_WINDOW_RESIZABLE, &window, &renderer)) {
        SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    // First image, waiting for user input
    SDL_SetRenderDrawColorFloat(renderer, 0.3f, 0.3f, 0.3f, 1.0f);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColorFloat(renderer, 0.3f, 0.9f, 0.3f, 1.0f);
    SDL_SetRenderScale(renderer, 4.0f, 4.0f);
    SDL_RenderDebugText(renderer, 75.f, 85.f, "Type your input in the CLI");
    SDL_SetRenderScale(renderer, 1.0f, 1.0f);
    SDL_RenderPresent(renderer);

    // System variables initialization;
    int n;
    std::cin >> n;
    solve_machine = new solver(n);

    return SDL_APP_CONTINUE;  /* carry on with the program! */
}

/* This function runs when a new event (mouse input, keypresses, etc) occurs. */
SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;  /* end the program, reporting success to the OS. */
    }
    return SDL_APP_CONTINUE;  /* carry on with the program! */
}

/* This function runs once per frame, and is the heart of the program. */
SDL_AppResult SDL_AppIterate(void *appstate)
{
    if(update_tick--==0){
        solve_machine->update();

        

        update_tick = FPS * seconds_per_update;
    }
    /* clear the window to the draw color. */
    SDL_SetRenderDrawColorFloat(renderer, 0.3f, 0.3f, 0.3f, 1.0f);
    SDL_RenderClear(renderer);
    solve_machine->render(renderer, window);
    /* put the newly-cleared rendering on the screen. */
    SDL_RenderPresent(renderer);

    return SDL_APP_CONTINUE;  /* carry on with the program! */
}

/* This function runs once at shutdown. */
void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    delete solve_machine;
    /* SDL will clean up the window/renderer for us. */
}
