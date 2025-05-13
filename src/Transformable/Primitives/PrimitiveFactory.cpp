#include "PrimitiveFactory.hpp"
#include "Sphere.hpp"
#include "Plane.hpp"
#include "Cylinder.hpp"
#include "Cone.hpp"
#include <memory>
#include <string>

namespace Primitives {

std::unique_ptr<IPrimitive> PrimitiveFactory::createPrimitive(
    const std::string& type,
    const Math::Point3D& position,
    const Math::Vector3D& param,
    const Math::Vector3D& color
) {
    if (type == "sphere") {
        return std::make_unique<Sphere>(position, param._x, color);
    } else if (type == "plane") {
        return std::make_unique<Plane>(position, param, color);
    } else if (type == "cylinder") {
        return std::make_unique<Cylinder>(position, param._x, param._y, color);
    } else if (type == "cone") {
        return std::make_unique<Cone>(position, param._x, param._y, color);
    }
    return nullptr;
}

}
