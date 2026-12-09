#ifndef RENDERER_HPP
#define RENDERER_HPP

#include <SDL3/SDL.h>

#include <vector>

#include "Colors.hpp"

class Window;
struct SDL_Renderer;
class Camera;
namespace Math {struct Vec2;}

class Board;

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

    void BuildBoardMesh(const Board& board, float originX, float originY);
    void DrawBoard(const Camera& camera, float windowWidth, float windowHeight);

    SDL_Renderer* GetNative() const { return renderer; }
private:
    SDL_Renderer* renderer;

    std::vector<SDL_Vertex> worldBoardVertices;
    std::vector<int> boardIndices;

    std::vector<SDL_Vertex> screenBoardVertices;
};

#endif // RENDERER_HPP