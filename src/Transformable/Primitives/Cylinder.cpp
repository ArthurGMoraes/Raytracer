#include "Cylinder.hpp" // Certifique-se de que o cabeçalho correto está incluído
#include "Ray.hpp"      // Para a definição de RayTracer::Ray
#include <cmath>        // Para funções matemáticas como std::sqrt

namespace Primitives {

Cylinder::Cylinder(const Math::Point3D& center, double radius, double length, const Math::Vector3D& color)
    : _center(center), _radius(radius), _height(length), _color(color) {}

bool Cylinder::hits(const RayTracer::Ray& ray, double& t) const {
    // project onto XZ‑plane: (x - cx)^2 + (z - cz)^2 = r^2
    Math::Vector3D d = ray._direction;
    Math::Vector3D o = ray._origin - _center;
    double a = d._x * d._x + d._z * d._z;
    double b = 2.0 * (o._x * d._x + o._z * d._z);
    double c = o._x * o._x + o._z * o._z - _radius * _radius;
    double disc = b*b - 4*a*c;
    if (disc < 0.0) return false;
    double sqrtD = std::sqrt(disc);
    double t0 = (-b - sqrtD) / (2*a);
    double t1 = (-b + sqrtD) / (2*a);

    // pick smallest positive t whose y‐hit lies within [0, _height]
    double candidates[2] = {t0, t1};
    bool found = false;
    double bestT = 0;
    for (double tc : candidates) {
        if (tc <= 0) continue;
        double y_rel = o._y + d._y * tc;  // relative to bottom at center._y
        if (y_rel >= 0.0 && y_rel <= _height) {
            if (!found || tc < bestT) { bestT = tc; found = true; }
        }
    }
    if (!found) return false;
    t = bestT;
    return true;
}

Math::Vector3D Cylinder::getNormalAt(const Math::Point3D& point) const {
    Math::Vector3D normal = point - _center;
    normal._y = 0; // Ignorar a componente Y para cilindros
    return normal.normalize(); // Certifique-se de que normalize() está implementado corretamente
}

Math::Vector3D Cylinder::getColor() const {
    return _color;
}

}