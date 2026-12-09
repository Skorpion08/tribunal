#ifndef BOARD_HPP
#define BOARD_HPP

enum class TileType : int
{
    // General tile types, land must be replaced by a valid resource or special tile
    Ocean = -1,
    Sea = 0,
    Land = 1,

    // Resource tiles
    Hills,
    Forests,
    Pastures,
    Fields,
    Mountains,

    // Special tiles
    Desert
};

// Hexagonal tile radius, it's our world unit so it's 1
constexpr float hexTileRadius = 1.0f;

// We use axial coordinates to represent a pointy top hex grid
// q axis: points straight right (East) R*[sqrt(3), 0]
// r axis: skewed by 60 degrees points down-right (Southeast) R*[sqrt(3)/2, 3/2]

// TODO: Make a coolastic visualization in the docs because it's pretty weird but cool
class Tile
{
public:


    TileType type = TileType::Sea;

    int vertices[6]; // stores indices
};

// Represents a vertex on a tile, the intersection where 3 paths meet
class Crossroads
{
    
};

// Connects crossroads
class Path
{

};

constexpr int boardWidth = 9;
constexpr int boardHeight = 9;

// Uses axial coordinates
class Board
{
public:
    Board();

    const Tile* GetTile(int q, int r) const;

    float GetOriginX() const { return originX; }
    float GetOriginY() const { return originY; }

private:
    Tile tiles[boardHeight][boardWidth];
    //Crossroads crossroads
    //Path paths

    float originX, originY;
};

#endif // BOARD_HPP