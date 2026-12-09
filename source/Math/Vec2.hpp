#ifndef VEC2_HPP
#define VEC2_HPP

#include "MathConstants.hpp"

#include <cmath>

namespace Math
{
    struct Vec2
    {
        float x=0.0f, y=0.0f;

        constexpr Vec2& operator+=(Vec2 rhs) noexcept
        {
            x += rhs.x;
            y += rhs.y;
            return *this;
        }

        constexpr Vec2& operator-=(Vec2 rhs) noexcept
        {
            x -= rhs.x;
            y -= rhs.y;
            return *this;
        }

        constexpr Vec2& operator*=(float scalar) noexcept
        {
            x *= scalar;
            y *= scalar;
            return *this;
        }

        constexpr Vec2& operator/=(float scalar) noexcept
        {
            x /= scalar;
            y/= scalar;
            return *this;
        }

        constexpr Vec2 operator-() const noexcept
        {
            return {-x, -y};
        }

        constexpr float GetMagnitudeSquared() const noexcept
        {
            return x*x + y*y;
        }

        float GetMagnitude() const
        {
            return std::sqrt(GetMagnitudeSquared());
        }

        
        void Normalize(float epsilon = EPSILON)
        {
            float magnitudeSquared = GetMagnitudeSquared();
            if(magnitudeSquared > epsilon * epsilon)
            {
                float invertedMagnitude = 1.0f / std::sqrt(magnitudeSquared);
                x *= invertedMagnitude;
                y *= invertedMagnitude;
            }
            else
            {
                x=0.0f; y=0.0f;
            }
        }

        Vec2 GetNormalized(float epsilon = EPSILON) const
        {
            Vec2 copy = *this;
            copy.Normalize(epsilon);
            return copy;
        }
    };

    inline constexpr Vec2 operator+(Vec2 a, Vec2 b) noexcept
    {
        return {a.x + b.x, a.y + b.y};
    }

    inline constexpr Vec2 operator-(Vec2 a, Vec2 b) noexcept
    {
        return {a.x - b.x, a.y - b.y};
    }

    inline constexpr Vec2 operator*(Vec2 v, float scalar) noexcept
    {
        return {v.x * scalar, v.y * scalar};
    }

    inline constexpr Vec2 operator*(float scalar, Vec2 v) noexcept
    {
        return {scalar * v.x, scalar * v.y};
    }

    inline constexpr Vec2 operator/(Vec2 v, float scalar) noexcept
    {
        return {v.x/scalar, v.y/scalar};
    }
    
    inline constexpr bool operator==(Vec2 a, Vec2 b) noexcept
    {
        return a.x == b.x && a.y == b.y;
    }

    inline constexpr bool operator!=(Vec2 a, Vec2 b) noexcept
    {
        return !(a == b);
    }

    inline constexpr float Dot(Vec2 a, Vec2 b) noexcept
    {
        return a.x * b.x + a.y * b.y;
    }

    inline Vec2 Normalize(Vec2 v, float epsilon = EPSILON)
    {
        return v.GetNormalized(epsilon);
    }

    inline constexpr float DistanceSquared(Vec2 a, Vec2 b) noexcept
    {
        return (b - a).GetMagnitudeSquared();
    }

    inline float Distance(Vec2 a, Vec2 b)
    {
        return (b - a).GetMagnitude();
    }

    inline constexpr bool NearlyEqual(Vec2 a, Vec2 b, float epsilon = EPSILON) noexcept
    {
        return DistanceSquared(a, b) <= epsilon * epsilon;
    }

    inline constexpr Vec2 Min(Vec2 a, Vec2 b) noexcept
    {
        return { a.x < b.x ? a.x : b.x, a.y < b.y ? a.y : b.y };
    }

    inline constexpr Vec2 Max(Vec2 a, Vec2 b) noexcept
    {
        return { a.x > b.x ? a.x : b.x, a.y > b.y ? a.y : b.y };
    }

    inline constexpr Vec2 Clamp(Vec2 v, Vec2 min, Vec2 max) noexcept
    {
        return Min(Max(v, min), max);
    }
    
    inline Vec2 ClampMagnitude(Vec2 v, float maxMagnitude)
    {
        if(maxMagnitude <= 0.0f) return {}; // what are we even supposed to do bro

        float magnitudeSquared = v.GetMagnitudeSquared();
        if(magnitudeSquared > maxMagnitude * maxMagnitude)
        {
            float magnitude = std::sqrt(magnitudeSquared);
            return v * (maxMagnitude / magnitude);
        }
        return v;
    }
}

#endif // VEC2_HPP