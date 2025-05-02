// Scene/Scene.hpp
#pragma once

#include "IPrimitive.hpp"
#include "ILight.hpp"
#include "Camera.hpp"

#include <vector>
#include <memory>

namespace Scene {

    class Scene {
    public:
        Scene(std::vector<std::unique_ptr<Primitives::IPrimitive>> primitives,
            std::vector<std::unique_ptr<Light::ILight>> lights,
            std::unique_ptr<Camera::Camera> camera)
            : _primitives(std::move(primitives)),
            _lights(std::move(lights)),
            _camera(std::move(camera)) {}

        const std::vector<std::unique_ptr<Primitives::IPrimitive>>& getPrimitives() const {
            return _primitives;
        }

        const std::vector<std::unique_ptr<Light::ILight>>& getLights() const {
            return _lights;
        }

        const Camera::Camera& getCamera() const {
            return *_camera;
        }

    private:
        std::vector<std::unique_ptr<Primitives::IPrimitive>> _primitives;
        std::vector<std::unique_ptr<Light::ILight>> _lights;
        std::unique_ptr<Camera::Camera> _camera;
    };

} // namespace Scene
