#include "PrimitiveFactory.hpp"
#include "Sphere.hpp"
#include "Plane.hpp"
#include "Cylinder.hpp"
#include "Cone.hpp"
#include "Rotated.hpp"
#include <memory>
#include <string>

namespace Primitives {

std::unique_ptr<IPrimitive> PrimitiveFactory::createPrimitive(
    const std::string& type,
    const Math::Point3D& position,
    const Math::Vector3D& param,
    const Math::Vector3D& color,
    const Math::Vector3D& rotation
) {
    std::unique_ptr<IPrimitive> base;

    if (type == "sphere") {
        base = std::make_unique<Sphere>(position, param._x, color);
    } else if (type == "plane") {
        base = std::make_unique<Plane>(position, param, color);
    } else if (type == "cylinder") {
        base = std::make_unique<Cylinder>(position, param._x, param._y, color);
    } else if (type == "cone") {
        base = std::make_unique<Cone>(position, param._x, param._y, color);
    } else {
        return nullptr;
    }

    if (rotation.length() > 0.0) {
        base = std::make_unique<Rotated>(std::move(base), rotation);
    }
    return base;
}

}
