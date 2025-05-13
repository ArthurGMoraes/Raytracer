// Scene/SceneBuilder.hpp
#pragma once

#include "Scene.hpp"

#include <string>

namespace Scene {

    class SceneBuilder {
    public:
        SceneBuilder& loadFromFile(const std::string& filename);
        std::unique_ptr<Scene> build();

    private:
        std::vector<std::unique_ptr<Primitives::IPrimitive>> _primitives;
        std::vector<std::unique_ptr<Light::ILight>> _lights;
        std::unique_ptr<Camera::Camera> _camera;
    };

} // namespace Scene
