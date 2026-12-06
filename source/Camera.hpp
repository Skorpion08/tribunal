#ifndef CAMERA_HPP
#define CAMERA_HPP

#include <algorithm>

class Camera
{
public:
    Camera() : posX(0.0f), posY(0.0f), zoom(1.0f) {}

    Camera(float _posX, float _posY, float _zoom = 1.0f) : posX(_posX), posY(_posY), zoom(_zoom) {}

    float GetPosX() const { return posX; }
    float GetPosY() const { return posY; }
    float GetZoom() const { return zoom; }

    void SetPosX(float _posX) { posX = _posX; }
    void SetPosY(float _posY) { posY = _posY; }
    void SetZoom(float _zoom) { zoom = std::clamp(_zoom, 0.25f, 2.0f); }

private:
    float posX, posY;
    float zoom;
};

#endif // CAMERA_HPP