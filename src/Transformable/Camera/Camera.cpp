#include "Camera.hpp"

namespace Camera {

Camera::Camera()
    : origin(0, 0, 0), screen() {}

Camera::Camera(const Math::Point3D& origin, const RayTracer::Rectangle3D& scr)
    : origin(origin), screen(scr) {}

Camera::Camera(const RayTracer::Rectangle3D& scr)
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

RayTracer::Ray Camera::ray(double u, double v) const {
    Math::Point3D target = screen.pointAt(u, v);
    Math::Vector3D direction = target - origin;
    return RayTracer::Ray(origin, direction);
}

} // namespace RayTracer
