#pragma once

#include "IPrimitive.hpp"

namespace Primitives {

class Sphere : public IPrimitive {
public:
    Sphere(const Math::Point3D& center, double radius, const Math::Vector3D& color);

    bool hits(const RayTracer::Ray& ray, double& t) const override;
    Math::Vector3D getNormalAt(const Math::Point3D& point) const override;
    Math::Vector3D getColor() const override;

private:
    Math::Point3D _center;
    double _radius;
    Math::Vector3D _color;
};

}
