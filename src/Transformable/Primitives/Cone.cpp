#include "Cone.hpp"
#include <cmath>

namespace Primitives {

Cone::Cone(const Math::Point3D& apex, double angle, double length, const Math::Vector3D& color)
    : _apex(apex), _k2(std::tan(angle) * std::tan(angle)), _height(length), _color(color) {}

bool Cone::hits(const RayTracer::Ray& ray, double& t) const {
    Math::Vector3D d = ray._direction;
    Math::Vector3D o = ray._origin - _apex;
    double dx = d._x, dy = d._y, dz = d._z;
    double ox = o._x, oy = o._y, oz = o._z;

    double A = dx*dx + dz*dz - _k2 * dy*dy;
    double B = 2*(ox*dx + oz*dz - _k2 * oy*dy);
    double C = ox*ox + oz*oz - _k2 * oy*oy;
    double disc = B*B - 4*A*C;
    if (disc < 0.0) return false;
    double sqrtD = std::sqrt(disc);
    double t0 = (-B - sqrtD) / (2*A);
    double t1 = (-B + sqrtD) / (2*A);

    // pick smallest positive t whose y‐hit lies within [0, _height]
    double candidates[2] = {t0, t1};
    bool found = false;
    double bestT = 0;
    for (double tc : candidates) {
        if (tc <= 0) continue;
        double y_rel = oy + dy * tc;  // relative to apex at y=0
        if (y_rel >= 0.0 && y_rel <= _height) {
            if (!found || tc < bestT) { bestT = tc; found = true; }
        }
    }
    if (!found) return false;
    t = bestT;
    return true;
}

Math::Vector3D Cone::getNormalAt(const Math::Point3D& point) const {
    Math::Vector3D v = point - _apex;
    v._y = -std::sqrt(v._x * v._x + v._z * v._z) / std::tan(std::atan(std::sqrt(_k2)));
    return v.normalize(); // Certifique-se de que normalize() está implementado corretamente
}

Math::Vector3D Cone::getColor() const {
    return _color;
}

}