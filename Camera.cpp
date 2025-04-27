#include "Camera.hpp"

namespace RayTracer {

Camera::Camera()
    : origin(0, 0, 0), screen() {}

Camera::Camera(const Rectangle3D& scr)
    : origin(0, 0, 0), screen(scr) {}

Camera::Camera(const Camera& other)
    : origin(other.origin), screen(other.screen) {}

Camera& Camera::operator=(const Camera& other) {
    if (this != &other) {
        origin = other.origin;
        screen = other.screen;
    }
    return *this;
}

Camera::~Camera() {}

Ray Camera::ray(double u, double v) const {
    Math::Point3D target = screen.pointAt(u, v);
    Math::Vector3D direction = target - origin;
    return Ray(origin, direction);
}

} // namespace RayTracer
