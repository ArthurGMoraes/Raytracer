#include "Plane.hpp"
#include <cmath>

namespace Primitives {

Plane::Plane(const Math::Point3D& point, const Math::Vector3D& normal, const Math::Vector3D& color)
    : _point(point), _normal(normal), _color(color) {}

bool Plane::hits(const RayTracer::Ray& ray, double& t) const {
    double denom = _normal.dot(ray._direction);
    if (std::abs(denom) < 1e-6) {
        return false; // parallel
    }

    Math::Vector3D diff = _point - ray._origin;
    t = _normal.dot(diff) / denom;
    return t >= 0;
}

Math::Vector3D Plane::getNormalAt(const Math::Point3D& /*point*/) const {
    return _normal; // constant normal
}

Math::Vector3D Plane::getColor() const {
    return _color;
}

}
