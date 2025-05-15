// Scene/SceneBuilder.hpp
#pragma once

#include "Scene.hpp"
#include "Camera.hpp"
#include "IPrimitive.hpp"
#include "ILight.hpp"

#include <memory>
#include <vector>
#include <string>

namespace Scene {

    class SceneBuilder {
    public:
        SceneBuilder& reset();

        SceneBuilder& setCamera(std::unique_ptr<Camera::Camera> camera);
        SceneBuilder& addPrimitive(std::unique_ptr<Primitives::IPrimitive> primitive);
        SceneBuilder& addLight(std::unique_ptr<Light::ILight> light);

        std::unique_ptr<Scene> build();

    private:
        std::vector<std::unique_ptr<Primitives::IPrimitive>> _primitives;
        std::vector<std::unique_ptr<Light::ILight>> _lights;
        std::unique_ptr<Camera::Camera> _camera;
    };

} // namespace Scene
