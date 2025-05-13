#include "Sphere.hpp"
#include <cmath>

namespace Primitives {

Sphere::Sphere(const Math::Point3D& center, double radius, const Math::Vector3D& color)
    : _center(center), _radius(radius), _color(color) {}

bool Sphere::hits(const RayTracer::Ray& ray, double& t) const {
    Math::Vector3D oc = ray._origin - _center;
    double a = ray._direction.dot(ray._direction);
    double b = 2.0 * oc.dot(ray._direction);
    double c = oc.dot(oc) - _radius * _radius;
    double discriminant = b * b - 4 * a * c;

    if (discriminant < 0) {
        return false;
    } else {
        t = (-b - std::sqrt(discriminant)) / (2.0 * a);
        return t >= 0;
    }
}

Math::Vector3D Sphere::getNormalAt(const Math::Point3D& point) const {
    return (point - _center).normalize(); // Certifique-se de que normalize() está implementado corretamente
}

Math::Vector3D Sphere::getColor() const {
    return _color;
}

}