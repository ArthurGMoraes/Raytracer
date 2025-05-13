#include <cmath>
#include "Vector3D.hpp"

namespace Math {

Math::Vector3D::Vector3D(double x, double y, double z) : _x(x), _y(y), _z(z) {}

double Vector3D::length() const{
    return std::sqrt(_x * _x + _y * _y + _z * _z);
}

double Vector3D::dot(const Vector3D& vec) const {
    return _x * vec._x + _y * vec._y + _z * vec._z;
}

Vector3D Vector3D::operator-() const {
    return Vector3D(-_x, -_y, -_z);
}

Vector3D Vector3D::operator+(Vector3D const &vec) const{
    return Vector3D(_x + vec._x, _y + vec._y, _z + vec._z);
}

Vector3D& Vector3D::operator+=(Vector3D const &vec){
    _x += vec._x;
    _y += vec._y;
    _z += vec._z;
    return *this;
}

Vector3D Vector3D::operator-(Vector3D const &vec) const{
    return Vector3D(_x - vec._x, _y - vec._y, _z - vec._z);
}

Vector3D& Vector3D::operator-=(Vector3D const &vec){
    _x -= vec._x;
    _y -= vec._y;
    _z -= vec._z;
    return *this;
}

Vector3D Vector3D::operator*(Vector3D const &vec) const{
    return Vector3D(_x * vec._x, _y * vec._y, _z * vec._z);
}

Vector3D& Vector3D::operator*=(Vector3D const &vec){
    _x *= vec._x;
    _y *= vec._y;
    _z *= vec._z;
    return *this;
}

Vector3D Vector3D::operator*(double scalar) const
{
return Vector3D(_x * scalar, _y * scalar, _z * scalar);
}

Vector3D Vector3D::operator/(double scalar) const {
    return Vector3D(_x / scalar, _y / scalar, _z / scalar);
}

Vector3D& Vector3D::operator/=(double scalar) {
    _x /= scalar; _y /= scalar; _z /= scalar;
    return *this;
}

Vector3D Vector3D::normalize() const {
    double len = this->length();
    if (len > 0) {
        return *this / len;
    }
    return Vector3D(0, 0, 0); // Return zero vector if length is zero
}

}
