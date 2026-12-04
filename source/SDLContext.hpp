#ifndef SDL_CONTEXT_HPP
#define SDL_CONTEXT_HPP

// Only responsible for initializing and cleaning up the SDL library and its critical systems

class SDLContext
{
public:
    SDLContext();
    ~SDLContext();

    // Prevent copying
    SDLContext(const SDLContext&) = delete;
    SDLContext& operator=(const SDLContext&) = delete;
    SDLContext(SDLContext&&) = delete;
    SDLContext& operator=(SDLContext&&) = delete;
};

#endif // SDL_CONTEXT_HPP