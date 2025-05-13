#pragma once

#include "ILight.hpp"

namespace Light {

    class Directional : public ILight {
    public:
        Directional(const Math::Vector3D &direction, float intensity)
            : _direction(direction), _intensity(intensity) {}

        Type getType() const override {
            return Type::Directional;
        }

        float getIntensity() const override {
            return _intensity;
        }

        Math::Vector3D getDirection() const override {
            return _direction;
        }

    private:
        Math::Vector3D _direction;
        float _intensity;
    };

} // namespace RayTracer
