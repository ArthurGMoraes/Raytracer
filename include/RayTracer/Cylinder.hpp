#pragma once

#include "IPrimitive.hpp"
#include "Ray.hpp"
#include "Vector3D.hpp"
#include "Point3D.hpp"

namespace RayTracer {

class Cylinder : public IPrimitive {
public:
    Cylinder(const Math::Point3D& center, double radius, double length, const Math::Vector3D& color);

    bool hits(const Ray& ray, double& t) const override;
    Math::Vector3D getNormalAt(const Math::Point3D& point) const override;
    Math::Vector3D getColor() const override;

private:
    Math::Point3D _center;
    double _radius;
    double _height;
    Math::Vector3D _color;
};

}