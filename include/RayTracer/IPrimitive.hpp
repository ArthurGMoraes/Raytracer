#pragma once

#include "Ray.hpp"
#include "Vector3D.hpp"
#include "Point3D.hpp"

namespace RayTracer {

class IPrimitive {
public:
    virtual ~IPrimitive() = default;
    virtual bool hits(const Ray& ray, double& t) const = 0;
    virtual Math::Vector3D getNormalAt(const Math::Point3D& point) const = 0;
    virtual Math::Vector3D getColor() const = 0;
};

}
