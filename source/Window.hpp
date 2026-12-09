#ifndef WINDOW_HPP
#define WINDOW_HPP

#include <string>

struct SDL_Window;
namespace Math { struct Vec2; }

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

    // Os window size not accounting for high dpi
    int GetWidth() const;
    int GetHeight() const;

    // Drawable client area in physical pixels
    // Different from normal window size check sdl docs for info if you forget
    Math::Vec2 GetPixelSize() const;
    float GetWindowDisplayScale() const;

    SDL_Window* GetNative() const { return window; }
private:
    SDL_Window* window;
};

#endif // WINDOW_HPP