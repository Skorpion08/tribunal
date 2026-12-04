#include "Window.hpp"

#include <SDL3/SDL.h>

#include "TribunalException.hpp"

Window::Window(const std::string& title, int width, int height)
{
    window = SDL_CreateWindow(title.c_str(), width, height, 0);
    if(!window)
    {
        throw TribunalException(SDL_LOG_CATEGORY_APPLICATION, std::string("Failed to create SDL window: ") + SDL_GetError());
    }

    SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "SDL Window initialized");
}

Window::~Window()
{
    if (window) 
    {
        SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "SDL Window shut down cleanly");
        SDL_DestroyWindow(window);
        window = nullptr;
    }
}

std::string Window::GetTitle() const
{
    return SDL_GetWindowTitle(window);
}

int Window::GetWidth() const
{
    int w=0;
    SDL_GetWindowSize(window, &w, nullptr);
    return w;
}

int Window::GetHeight() const
{
    int h=0;
    SDL_GetWindowSize(window, nullptr, &h);
    return h;
}