#ifndef COLOR_HPP
#define COLOR_HPP

#include <cstdint>

struct Color
{
    uint8_t r = 0;
    uint8_t g = 0;
    uint8_t b = 0;
    uint8_t a = 255;

    constexpr bool operator==(const Color&) const noexcept = default;
};

namespace Colors
{
    inline constexpr Color Transparent = {0, 0, 0, 0};
    inline constexpr Color White = {255, 255, 255, 255};
    inline constexpr Color Black = {0, 0, 0, 255};
    inline constexpr Color Fallback = {255, 0, 255, 255}; // Magenta

    inline constexpr Color Ocean = {34, 112, 234, 255};
    inline constexpr Color Border = {44, 33, 11, 255};

    inline constexpr Color Sea = {55, 174, 255, 255};
    inline constexpr Color Land = {125, 85, 59, 255};

    // Resource tiles
    inline constexpr Color Hills = {241, 49, 5, 255};
    inline constexpr Color Forests = {42, 104, 13, 255};
    inline constexpr Color Pastures = {102, 255, 58, 255};
    inline constexpr Color Fields = {244, 195, 46, 255};
    inline constexpr Color Mountains = {91, 81, 99, 255};

    // Special tiles
    inline constexpr Color Desert = {255, 236, 175, 255};
}

#endif // COLOR_HPP