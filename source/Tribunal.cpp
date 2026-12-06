#include "Tribunal.hpp"

#include <SDL3/SDL.h>

#include "Math/MathConstants.hpp"

// System initialization depends on declaration order in the class
// Raii hell yeah (KN Rai referencja :o)
Tribunal::Tribunal() 
    : sdlContext(), window("Tribunal", 1280, 720), renderer(window), camera(0.0f, 0.0f), board(-(boardWidth-1) * hexTileRadius * SQRT3_2, -(boardHeight-1) * hexTileRadius * 0.75f) // we center the board to the world origin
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

        renderer.Clear(Colors::Sea);

        renderer.DrawBoard(camera, window.GetWidth(), window.GetHeight());

        renderer.Present();
    }
}