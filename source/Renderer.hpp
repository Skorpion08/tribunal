#ifndef RENDERER_HPP
#define RENDERER_HPP

#include "Colors.hpp"

class Window;
struct SDL_Renderer;

class Renderer
{
public:
    Renderer(const Window& window);
    ~Renderer();

    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;

    Renderer(Renderer&&) = delete;
    Renderer& operator=(Renderer&&) = delete;

    void Clear(Color color);
    void Present();

    SDL_Renderer* GetNative() const { return renderer; }
private:
    SDL_Renderer* renderer;
};

#endif // RENDERER_HPP