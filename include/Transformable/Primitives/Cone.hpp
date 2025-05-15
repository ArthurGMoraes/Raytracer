#pragma once

#include "IPrimitive.hpp"
#include "Point3D.hpp"
#include "Vector3D.hpp"
#include "Ray.hpp"

namespace Primitives {

class Cone : public IPrimitive {
public:
    Cone(const Math::Point3D& apex, double radius, double height, const Math::Vector3D& color);

    bool hits(const RayTracer::Ray& ray, double& t) const override;
    Math::Vector3D getNormalAt(const Math::Point3D& point) const override;
    Math::Vector3D getColor() const override;

private:
    Math::Point3D _apex;
    double _radius;
    double _height;
    Math::Vector3D _color;
    double _k;
};

}
