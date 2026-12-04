#ifndef WINDOW_HPP
#define WINDOW_HPP

#include <string>

struct SDL_Window;

class Window
{
public:
    Window(const std::string& title, int width, int height);
    ~Window();

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    Window(Window&&) = delete;
    Window& operator=(Window&&) = delete;

    std::string GetTitle() const;

    int GetWidth() const;
    int GetHeight() const;

    SDL_Window* GetNative() const { return window; }
private:
    SDL_Window* window;
};

#endif // WINDOW_HPP