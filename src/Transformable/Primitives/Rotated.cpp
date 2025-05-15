#include "Rotated.hpp"
#include <cmath>

namespace Primitives {

static double deg2rad(double degrees) {
    return degrees * M_PI / 180.0;
}

Rotated::Rotated(std::unique_ptr<IPrimitive> base, const Math::Vector3D& rotation_deg)
    : _base(std::move(base)), _rotation_deg(rotation_deg) {}

Math::Point3D Rotated::rotatePoint(const Math::Point3D& p, bool inverse) const {
    Math::Vector3D v = {p._x, p._y, p._z};
    Math::Vector3D r = _rotation_deg * (inverse ? -1 : 1);

    // Rotação em torno de X
    double rx = deg2rad(r._x);
    double y = v._y * cos(rx) - v._z * sin(rx);
    double z = v._y * sin(rx) + v._z * cos(rx);
    v._y = y;
    v._z = z;

    // Rotação em torno de Y
    double ry = deg2rad(r._y);
    double x = v._x * cos(ry) + v._z * sin(ry);
    z = -v._x * sin(ry) + v._z * cos(ry);
    v._x = x;
    v._z = z;

    // Rotação em torno de Z
    double rz = deg2rad(r._z);
    x = v._x * cos(rz) - v._y * sin(rz);
    y = v._x * sin(rz) + v._y * cos(rz);
    v._x = x;
    v._y = y;

    return Math::Point3D(v._x, v._y, v._z);
}

Math::Vector3D Rotated::rotateVector(const Math::Vector3D& v0, bool inverse) const {
    Math::Point3D p(v0._x, v0._y, v0._z);
    Math::Point3D p_rot = rotatePoint(p, inverse);
    return p_rot - Math::Point3D(0, 0, 0);
}

bool Rotated::hits(const RayTracer::Ray& ray, double& t) const {
    Math::Point3D rotated_origin = rotatePoint(ray._origin, true);
    Math::Vector3D rotated_dir = rotateVector(ray._direction, true);
    RayTracer::Ray rotated_ray(rotated_origin, rotated_dir);
    return _base->hits(rotated_ray, t);
}

Math::Vector3D Rotated::getNormalAt(const Math::Point3D& point) const {
    Math::Point3D unrotated_point = rotatePoint(point, true);
    Math::Vector3D normal = _base->getNormalAt(unrotated_point);
    return rotateVector(normal, false); // volta à orientação global
}

Math::Vector3D Rotated::getColor() const {
    return _base->getColor();
}

}
