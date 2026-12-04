#include "Tribunal.hpp"

#include <SDL3/SDL.h>

// System initialization depends on declaration order in the class
// Raii hell yeah
Tribunal::Tribunal() : sdlContext(), window("Tribunal", 1280, 720), renderer(window)
{
    SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "Application initialized");
}

Tribunal::~Tribunal()
{
    SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "Application shut down cleanly");
}

void Tribunal::Run()
{
    isRunning = true;

    while(isRunning)
    {
        SDL_Event e;
        while(SDL_PollEvent(&e))
        {
            if(e.type == SDL_EVENT_QUIT)
            {
                SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "Quit requested by user");
                isRunning = false;
                break;
            }
        }
        if(!isRunning) break;

        renderer.Clear(Colors::OceanWater);

        renderer.Present();
    }
}