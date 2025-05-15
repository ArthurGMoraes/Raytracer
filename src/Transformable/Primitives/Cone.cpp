#include "Cone.hpp"
#include "Ray.hpp"
#include <cmath>

namespace Primitives {

Cone::Cone(const Math::Point3D& apex, double radius, double height, const Math::Vector3D& color)
    : _apex(apex), _radius(radius), _height(height), _color(color), _k((radius / height) * (radius / height)) {}

bool Cone::hits(const RayTracer::Ray& ray, double& t) const {
    Math::Vector3D d = ray._direction;
    Math::Vector3D o = ray._origin - _apex;

    double a = d._x * d._x + d._z * d._z - _k * d._y * d._y;
    double b = 2.0 * (o._x * d._x + o._z * d._z - _k * o._y * d._y);
    double c = o._x * o._x + o._z * o._z - _k * o._y * o._y;

    double disc = b * b - 4 * a * c;
    if (disc < 0.0) return false;

    double sqrtD = std::sqrt(disc);
    double t0 = (-b - sqrtD) / (2 * a);
    double t1 = (-b + sqrtD) / (2 * a);

    double candidates[2] = {t0, t1};
    bool found = false;
    double bestT = 0;

    for (double tc : candidates) {
        if (tc <= 0) continue;
        double y_rel = o._y + d._y * tc;
        if (y_rel >= 0.0 && y_rel <= _height) {
            if (!found || tc < bestT) { bestT = tc; found = true; }
        }
    }

    if (!found) return false;
    t = bestT;
    return true;
}

Math::Vector3D Cone::getNormalAt(const Math::Point3D& point) const {
    Math::Vector3D normal = point - _apex;
    normal._y = -_k * std::sqrt(normal._x * normal._x + normal._z * normal._z) / _radius;
    return normal.normalize();
}

Math::Vector3D Cone::getColor() const {
    return _color;
}

}
