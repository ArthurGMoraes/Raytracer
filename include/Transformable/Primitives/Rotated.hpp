#pragma once

#include "IPrimitive.hpp"
#include "Ray.hpp"
#include "Vector3D.hpp"
#include <memory>

namespace Primitives {

class Rotated : public IPrimitive {
public:
    Rotated(std::unique_ptr<IPrimitive> base, const Math::Vector3D& rotation_deg);

    bool hits(const RayTracer::Ray& ray, double& t) const override;
    Math::Vector3D getNormalAt(const Math::Point3D& point) const override;
    Math::Vector3D getColor() const override;

private:
    std::unique_ptr<IPrimitive> _base;
    Math::Vector3D _rotation_deg;

    // utilitários internos
    Math::Point3D rotatePoint(const Math::Point3D& p, bool inverse) const;
    Math::Vector3D rotateVector(const Math::Vector3D& v, bool inverse) const;
};

}
