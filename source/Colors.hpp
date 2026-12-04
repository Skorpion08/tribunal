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
    inline constexpr Color Transparent {   0,   0,   0,   0 };
    inline constexpr Color White       { 255, 255, 255, 255 };
    inline constexpr Color Black       {   0,   0,   0, 255 };

    inline constexpr Color Background  {  30,  35,  45, 255 };
    inline constexpr Color OceanWater  {  42, 118, 178, 255 };
    inline constexpr Color SandBorder  { 228, 208, 152, 255 };
}

#endif // COLOR_HPP