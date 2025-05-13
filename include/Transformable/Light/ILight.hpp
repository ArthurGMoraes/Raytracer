// RayTracer/Light.hpp
#pragma once

#include "Vector3D.hpp"

namespace Light {

    class ILight {
    public:
        virtual ~ILight() = default;

        enum class Type {
            Ambient,
            Directional
        };

        virtual Type getType() const = 0;

        // Returns light intensity (e.g., 0.4 for ambient, 0.6 for directional)
        virtual float getIntensity() const = 0;

        // For directional lights: returns the direction vector
        virtual Math::Vector3D getDirection() const = 0;
    };

} // namespace Light
