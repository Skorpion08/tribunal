#include "Renderer.hpp"

#include <SDL3/SDL.h>

#include "TribunalException.hpp"
#include "Window.hpp"

Renderer::Renderer(const Window& window)
{
    renderer = SDL_CreateRenderer(window.GetNative(), nullptr);
    if(!renderer)
    {
        throw TribunalException(SDL_LOG_CATEGORY_APPLICATION, std::string("Could not initialize renderer: ") + SDL_GetError());
    }

    SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "SDL Renderer initialized (backend: %s)", SDL_GetRendererName(renderer));
}

Renderer::~Renderer()
{
    if(renderer)
    {
        SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "SDL Renderer shut down cleanly");
        SDL_DestroyRenderer(renderer);
        renderer = nullptr;
    }
}

void Renderer::Clear(Color color)
{
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    SDL_RenderClear(renderer);
}

void Renderer::Present()
{
    SDL_RenderPresent(renderer);
}