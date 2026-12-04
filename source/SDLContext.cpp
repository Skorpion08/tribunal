#include "SDLContext.hpp"

#include <SDL3/SDL.h>

#include "TribunalException.hpp"

SDLContext::SDLContext()
{
    if(!SDL_Init(SDL_INIT_VIDEO))
    {
        throw TribunalException(SDL_LOG_CATEGORY_APPLICATION, std::string("SDL could not initialize! ") + SDL_GetError());
    }
    SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "Video subsystem initialized (driver: %s)", SDL_GetCurrentVideoDriver());
}

SDLContext::~SDLContext()
{
    SDL_Quit();

    SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "SDL shut down cleanly");
}