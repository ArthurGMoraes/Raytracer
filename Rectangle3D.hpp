#pragma once
#include "Point3D.hpp"
#include "Vector3D.hpp"

namespace RayTracer {

class Rectangle3D {
    public: 
    Math::Point3D origin;
    Math::Vector3D bottom_side;
    Math::Vector3D left_side;

    Rectangle3D() = default;

    Rectangle3D(const Math::Point3D& origin, const Math::Vector3D& bottom, const Math::Vector3D& left)
        : origin(origin), bottom_side(bottom), left_side(left) {}

    Math::Point3D pointAt(double u, double v) const {
        return origin + bottom_side * u + left_side * v;

    }
};
}