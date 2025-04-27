#pragma once

#include "IPrimitive.hpp"

namespace RayTracer {

class Plane : public IPrimitive {
public:
    Plane(const Math::Point3D& point, const Math::Vector3D& normal, const Math::Vector3D& color);

    bool hits(const Ray& ray, double& t) const override;
    Math::Vector3D getNormalAt(const Math::Point3D& point) const override;
    Math::Vector3D getColor() const override;

private:
    Math::Point3D _point;
    Math::Vector3D _normal;
    Math::Vector3D _color;
};

}
