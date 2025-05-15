#pragma once

#include "IPrimitive.hpp"
#include <memory>
#include <string>
#include "Point3D.hpp"
#include "Vector3D.hpp"
#include "Rotated.hpp"

namespace Primitives {

class PrimitiveFactory {
public:
    static std::unique_ptr<IPrimitive> createPrimitive(
        const std::string& type,
        const Math::Point3D& position,
        const Math::Vector3D& param, // radius for sphere, normal for plane
        const Math::Vector3D& color,
        const Math::Vector3D& rotation = Math::Vector3D(0, 0, 0)
    );
};

}
