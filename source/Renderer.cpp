#include "Renderer.hpp"

#include "TribunalException.hpp"
#include "Window.hpp"
#include "Board.hpp"

#include "Math/MathConstants.hpp"

#include "Camera.hpp"

#include <cmath>
#include <array>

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

Color GetTileColor(TileType type)
{
    switch(type)
    {
        case TileType::Ocean: return Colors::Ocean;

        case TileType::Sea: return Colors::Sea;
        case TileType::Land:return Colors::Land;

        case TileType::Hills: return Colors::Hills;
        case TileType::Forests: return Colors::Forests;
        case TileType::Pastures: return Colors::Pastures;
        case TileType::Fields: return Colors::Fields;
        case TileType::Mountains: return Colors::Mountains;

        // Special tiles
        case TileType::Desert: return Colors::Desert;
    }

    return Colors::Fallback; // No color found welp magenta it is
}

// Radius = 1.0f hexagon, we start from the top vertex CCW
constexpr std::array<SDL_FPoint, 6> unitHexCorners = {{
    {  0.0f,            -1.0f },
    { -Math::SQRT3_2,   -0.5f },
    { -Math::SQRT3_2,    0.5f },
    {  0.0f,             1.0f },
    {  Math::SQRT3_2,    0.5f },
    {  Math::SQRT3_2,   -0.5f }
}};

void Renderer::BuildBoardMesh(const Board &board, float originX, float originY)
{
    worldBoardVertices.clear();
    boardIndices.clear();

    for (int row = 0; row < boardHeight; ++row)
    {
        for (int col = 0; col < boardWidth; ++col)
        {
            int q = col - (row >> 1);
            int r = row;

            const Tile* tile = board.GetTile(q, r);
            if (!tile || tile->type == TileType::Ocean) continue;

            // Matlab magic :o
            SDL_FPoint center = 
            {
                originX + hexTileRadius * (Math::SQRT3 * q + r * Math::SQRT3_2),
                originY + hexTileRadius * 1.5f * r
            };

            if(tile->type != TileType::Sea)
            {
                Color color = Colors::Border;
                SDL_FColor sdlColor = {color.r/255.0f, color.g/255.0f, color.b/255.0f, color.a/255.0f};

                int baseVertexIndex = static_cast<int>(worldBoardVertices.size());

                // We construct the vertices relative to the center with the offsets from the precalculated unitHexagon
                for (int i = 0; i < 6; ++i)
                {
                    SDL_FPoint pos =
                    {
                        center.x + hexTileRadius * 1.1f * unitHexCorners[i].x,
                        center.y + hexTileRadius * 1.1f * unitHexCorners[i].y
                    };
                    worldBoardVertices.push_back({ pos, sdlColor, { 0.0f, 0.0f } });
                }

                // We construct a hexagon out of 4 triangles
                static constexpr std::array<int, 3 * 4> hexIndices = {
                    0, 1, 5,
                    5, 1, 4,
                    4, 1, 2,
                    2, 3, 4
                };
                for(int i = 0; i < hexIndices.size(); ++i)
                {
                    boardIndices.push_back(baseVertexIndex + hexIndices[i]);
                }
            }

            Color color = GetTileColor(tile->type);
            SDL_FColor sdlColor = {color.r/255.0f, color.g/255.0f, color.b/255.0f, color.a/255.0f};

            int baseVertexIndex = static_cast<int>(worldBoardVertices.size());

            // We construct the vertices relative to the center with the offsets from the precalculated unitHexagon
            for (int i = 0; i < 6; ++i)
            {
                SDL_FPoint pos =
                {
                    center.x + hexTileRadius * 0.9f * unitHexCorners[i].x,
                    center.y + hexTileRadius * 0.9f * unitHexCorners[i].y
                };
                worldBoardVertices.push_back({ pos, sdlColor, { 0.0f, 0.0f } });
            }

            // We construct a hexagon out of 4 triangles
            static constexpr std::array<int, 3 * 4> hexIndices = {
                0, 1, 5,
                5, 1, 4,
                4, 1, 2,
                2, 3, 4
            };
            for(int i = 0; i < hexIndices.size(); ++i)
            {
                boardIndices.push_back(baseVertexIndex + hexIndices[i]);
            }
        }
    }
}

void Renderer::DrawBoard(const Camera& camera, float windowWidth, float windowHeight)
{
    if(worldBoardVertices.empty()) return;

    screenBoardVertices = worldBoardVertices;
    for(int i = 0; i < screenBoardVertices.size(); ++i)
    {
        SDL_FPoint& pos = screenBoardVertices[i].position;
        Math::Vec2 screenPos = camera.WorldToScreen({pos.x, pos.y});
        pos = {screenPos.x, screenPos.y};
    }

    SDL_RenderGeometry(renderer, nullptr, screenBoardVertices.data(), screenBoardVertices.size(), boardIndices.data(), boardIndices.size());
}