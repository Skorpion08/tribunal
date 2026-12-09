#ifndef CAMERA_HPP
#define CAMERA_HPP

#include "Math/Vec2.hpp"

#include <algorithm>
#include <SDL3/SDL_log.h>
class Camera
{
public:
    static constexpr float MIN_ZOOM = 0.6f;
    static constexpr float MAX_ZOOM = 4.0f;
    static constexpr float PIXELS_PER_UNIT = 60.0f;

    Camera(Math::Vec2 _viewportSize, float _displayScale=1.0f, Math::Vec2 _pos={}, float _zoom = 1.0f) 
        : viewportSize(_viewportSize), displayScale(_displayScale), pos(_pos), zoom(std::clamp(_zoom, MIN_ZOOM, MAX_ZOOM)) {}

    Math::Vec2 GetPos() const { return pos; }
    float GetZoom() const { return zoom ; }

    float GetPixelScale() const
    {
        return GetZoom() * PIXELS_PER_UNIT * displayScale;
    }

    void SetPos(Math::Vec2 _pos);
    void Move(Math::Vec2 delta);
    void SetZoom(float _zoom) { zoom = std::clamp(_zoom, MIN_ZOOM, MAX_ZOOM); }

    void SetViewportSize(Math::Vec2 _viewportSize) { viewportSize = _viewportSize; }
    void SetDisplayScale(float _displayScale) { displayScale = _displayScale; }

    Math::Vec2 ScreenToWorld(Math::Vec2 screenPos) const
    {
        return pos + (screenPos - viewportSize*0.5f) / GetPixelScale();
    }

    Math::Vec2 WorldToScreen(Math::Vec2 worldPos) const
    {
        return (worldPos - pos) * GetPixelScale() + viewportSize*0.5f;
    }

    // zoom relative to mouse cursor
    void ZoomAt(float newZoom, Math::Vec2 mouseScreenPos);

private:
    Math::Vec2 pos;
    float zoom;

    Math::Vec2 viewportSize;
    float displayScale;
};

#endif // CAMERA_HPP