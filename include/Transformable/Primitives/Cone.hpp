#pragma once

#include "IPrimitive.hpp"
#include "Ray.hpp"
#include "Vector3D.hpp"
#include "Point3D.hpp"

namespace Primitives {

class Cone : public IPrimitive {
public:
    // angle is the half‐angle at the apex, in radians
    Cone(const Math::Point3D& apex, double angle, double length, const Math::Vector3D& color);

    bool hits(const RayTracer::Ray& ray, double& t) const override;
    Math::Vector3D getNormalAt(const Math::Point3D& point) const override;
    Math::Vector3D getColor() const override;

private:
    Math::Point3D _apex;
    double _k2; // tan(angle)^2
    double _height;
    Math::Vector3D _color;
};

}