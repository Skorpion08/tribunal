#include "Camera.hpp"

void Camera::SetPos(Math::Vec2 _pos)
{
    // We could do some clamping here
    pos = _pos;
}

void Camera::Move(Math::Vec2 delta)
{
    SetPos(GetPos() + delta);
}

void Camera::ZoomAt(float newZoom, Math::Vec2 mouseScreenPos)
{
    // We check the mouse world position before/after the zoom
    Math::Vec2 worldPosBefore = ScreenToWorld(mouseScreenPos);
    SetZoom(newZoom);
    Math::Vec2 worldPosAfter = ScreenToWorld(mouseScreenPos);

    // Me move the camera position to keep the cursor on the same world pos as before
    Move(worldPosBefore-worldPosAfter);
}