// RayTracer/AmbientLight.hpp
#pragma once

#include "ILight.hpp"

namespace Light {

    class Ambient : public ILight {
    public:
        explicit Ambient(float intensity)
            : _intensity(intensity) {}

        Type getType() const override {
            return Type::Ambient;
        }

        float getIntensity() const override {
            return _intensity;
        }

        Math::Vector3D getDirection() const override {
            return {0, 0, 0}; // No direction for ambient light
        }

    private:
        float _intensity;
    };

} // namespace RayTracer
