#include "Tribunal.hpp"

#include <SDL3/SDL.h>

#include "Math/MathConstants.hpp"

// System initialization depends on declaration order in the class
// Raii hell yeah (KN Rai referencja :o)
Tribunal::Tribunal() 
    : sdlContext(), window("Tribunal", 1280, 720), renderer(window), camera(window.GetPixelSize(), window.GetWindowDisplayScale()), board() // we center the board to the world origin
{
    renderer.BuildBoardMesh(board, board.GetOriginX(), board.GetOriginY());
    SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "Application initialized");
}

Tribunal::~Tribunal()
{
    SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "Application shut down cleanly");
}

void Tribunal::Run()
{
    isRunning = true;

    Uint64 previousTime = SDL_GetTicksNS();
    Uint64 currentTime = 0;

    bool isPanning = false;
    Math::Vec2 previousPanPos{};

    while(isRunning)
    {
        // calculate dt
        currentTime = SDL_GetTicksNS();
        float deltaTime = (currentTime - previousTime) / 1000000000.0f; // calculate dt and convert to seconds from ns
        previousTime = currentTime;

        if(deltaTime > 0.1f) deltaTime = 0.1f;

        SDL_Event e;
        while(SDL_PollEvent(&e))
        {
            SDL_ConvertEventToRenderCoordinates(renderer.GetNative(), &e);
            
            if(e.type == SDL_EVENT_QUIT)
            {
                SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "Quit requested by user");
                isRunning = false;
                break;
            }
            else if(e.type == SDL_EVENT_MOUSE_BUTTON_DOWN && e.button.button == SDL_BUTTON_MIDDLE)
            {
                isPanning = true;
                SDL_SetWindowRelativeMouseMode(window.GetNative(), true);

                SDL_MouseButtonFlags buttons = SDL_GetMouseState(&previousPanPos.x, &previousPanPos.y);
            }
            else if(e.type == SDL_EVENT_MOUSE_BUTTON_UP && e.button.button == SDL_BUTTON_MIDDLE)
            {
                isPanning = false;
                SDL_SetWindowRelativeMouseMode(window.GetNative(), false);
                previousPanPos={};
            }
            else if(e.type == SDL_EVENT_MOUSE_WHEEL)
            {
                float mouseX = 0.0f;
                float mouseY = 0.0f;
                SDL_MouseButtonFlags buttons = SDL_GetMouseState(&mouseX, &mouseY);

                Math::Vec2 mousePosScreen{ mouseX, mouseY };

                float y = e.wheel.y;
                camera.ZoomAt(camera.GetZoom() * std::pow(1.1f, y), mousePosScreen);
            }
            else if(e.type == SDL_EVENT_MOUSE_MOTION && isPanning)
            {
                Math::Vec2 relativeMovement = Math::Vec2{e.motion.x, e.motion.y} - previousPanPos;
                relativeMovement/=camera.GetPixelScale();
                camera.Move(-relativeMovement);

                previousPanPos={e.motion.x, e.motion.y};
            }
            else if(e.type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED) // Update the camera data if window resized or smth
            {
                camera.SetViewportSize(window.GetPixelSize());
            }
            else if(e.type == SDL_EVENT_WINDOW_DISPLAY_SCALE_CHANGED)
            {
                camera.SetDisplayScale(window.GetWindowDisplayScale());
            }
        }
        if(!isRunning) break;

        const bool* keyboardState = SDL_GetKeyboardState(nullptr);
        
        Math::Vec2 dir{};
        if(keyboardState[SDL_SCANCODE_A] || keyboardState[SDL_SCANCODE_LEFT])
        {
            dir.x+=-1.0f;
        }
        if(keyboardState[SDL_SCANCODE_W] || keyboardState[SDL_SCANCODE_UP])
        {
            dir.y+=-1.0f;
        }
        if(keyboardState[SDL_SCANCODE_S] || keyboardState[SDL_SCANCODE_DOWN])
        {
            dir.y+=1.0f;
        }
        if(keyboardState[SDL_SCANCODE_D] || keyboardState[SDL_SCANCODE_RIGHT])
        {
            dir.x+=1.0f;
        }
        dir = Math::ClampMagnitude(dir, 1.0f);

        camera.Move(dir * 500.0f/camera.GetPixelScale() * deltaTime);
        renderer.Clear(Colors::Ocean);

        renderer.DrawBoard(camera, window.GetWidth(), window.GetHeight());

        renderer.Present();
    }
}