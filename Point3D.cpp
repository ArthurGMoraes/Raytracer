#include "Point3D.hpp"

namespace Math {

Point3D::Point3D(double x, double y, double z) : _x(x), _y(y), _z(z) {}

// Point + Vector => Point
Point3D Point3D::operator+(const Vector3D& vec) const {
    return Point3D(_x + vec._x, _y + vec._y, _z + vec._z);
}

// Point - Vector => Point
Point3D Point3D::operator-(const Vector3D& vec) const {
    return Point3D(_x - vec._x, _y - vec._y, _z - vec._z);
}

// Point - Point => Vector
Vector3D Point3D::operator-(const Point3D& other) const {
    return Vector3D(_x - other._x, _y - other._y, _z - other._z);
}

// Point += Vector
Point3D& Point3D::operator+=(const Vector3D& vec) {
    _x += vec._x;
    _y += vec._y;
    _z += vec._z;
    return *this;
}

// Point -= Vector
Point3D& Point3D::operator-=(const Vector3D& vec) {
    _x -= vec._x;
    _y -= vec._y;
    _z -= vec._z;
    return *this;
}

} 