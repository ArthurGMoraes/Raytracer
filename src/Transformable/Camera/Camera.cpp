#include "Camera.hpp"
#include <cmath>

namespace Camera {

Camera::Camera()
    : origin(0, 0, 0), screen() {}

Camera::Camera(const Math::Point3D& origin, const RayTracer::Rectangle3D& scr, int width, int height, double fov)
    : origin(origin), screen(scr), width(width), height(height), fov(fov) {}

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
    double fov = this->fov;
    double aspect = this->width / this->height;
    
    double px = (2.0 * u - 1.0) * aspect * std::tan(fov * 0.5 * M_PI / 180.0);
    double py = (2.0 * v - 1.0) * std::tan(fov * 0.5 * M_PI / 180.0);
    
    Math::Vector3D direction = Math::Vector3D(px, py, -1.0).normalize();
    return RayTracer::Ray(origin, direction);
}

} // namespace RayTracer
