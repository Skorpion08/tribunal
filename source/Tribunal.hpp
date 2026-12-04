#ifndef TRIBUNAL_HPP
#define TRIBUNAL_HPP

#include "SDLContext.hpp"
#include "Window.hpp"
#include "Renderer.hpp"

class Tribunal
{
public:
    Tribunal(); // Init all subsystems
    ~Tribunal();

    Tribunal(const Tribunal&) = delete;
    Tribunal& operator=(const Tribunal&) = delete;
    Tribunal(Tribunal&&) = delete;
    Tribunal& operator=(Tribunal&&) = delete;

    void Run();

private:
    SDLContext sdlContext;
    Window window;
    Renderer renderer;

    bool isRunning = false;
};

#endif // TRIBUNAL_HPP