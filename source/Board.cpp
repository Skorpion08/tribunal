#include "Board.hpp"

#include "Math/MathConstants.hpp"

Board::Board() : 
    originX(-(boardWidth-1) * hexTileRadius * Math::SQRT3_2), 
    originY(-(boardHeight-1) * hexTileRadius * 0.75f)
{
    int layout[boardHeight][boardWidth]{
        {-1,0, 0, 0, 0, 0, 0, 0, -1},
        {0, 0, 0, 0, 0, 0, 0, 0, -1},
        {0, 0, 0, 2, 3, 2, 0, 0, 0},
        {0, 0, 5, 2, 4, 5, 0, 0, -1},
        {0, 0, 3, 6, 7, 3, 5, 0, 0},
        {0, 0, 5, 4, 2, 4, 0, 0, -1},
        {0, 0, 0, 6, 2, 3, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, -1},
        {-1, 0, 0, 0, 0, 0, 0, 0, -1}
        };

    for(int row = 0; row < boardHeight; ++row)
    {
        for(int col = 0; col < boardWidth; ++col)
        {
            tiles[row][col].type = static_cast<TileType>(layout[row][col]);
        }
    }
}

const Tile* Board::GetTile(int q, int r) const
{
    // the r axis is slanted so we have to adjust
    int row = r;
    int col = q + (r >> 1); // equivalent to q + std::floor(r/2.0f)

    if(row < 0 || row >= boardHeight || col < 0 || col >= boardWidth)
        return nullptr;

    return &tiles[row][col];
}