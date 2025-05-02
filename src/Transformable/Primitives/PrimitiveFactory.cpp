#include "PrimitiveFactory.hpp"
#include "Sphere.hpp"
#include "Plane.hpp"

namespace Primitives {

std::unique_ptr<IPrimitive> PrimitiveFactory::createPrimitive(
    const std::string& type,
    const Math::Point3D& position,
    const Math::Vector3D& param,
    const Math::Vector3D& color
) {
    if (type == "sphere") {
        return std::make_unique<Sphere>(position, param._x, color); // param._x is radius
    } else if (type == "plane") {
        return std::make_unique<Plane>(position, param, color); // param is normal
    } else {
        throw std::runtime_error("Unknown primitive type: " + type);
    }
}

}
