// Scene/SceneBuilder.cpp
#include "SceneBuilder.hpp"

namespace Scene {

SceneBuilder& SceneBuilder::reset() {
    _primitives.clear();
    _lights.clear();
    _camera.reset();
    return *this;
}

SceneBuilder& SceneBuilder::setCamera(std::unique_ptr<Camera::Camera> camera) {
    _camera = std::move(camera);
    return *this;
}

SceneBuilder& SceneBuilder::addPrimitive(std::unique_ptr<Primitives::IPrimitive> primitive) {
    _primitives.push_back(std::move(primitive));
    return *this;
}

SceneBuilder& SceneBuilder::addLight(std::unique_ptr<Light::ILight> light) {
    _lights.push_back(std::move(light));
    return *this;
}

std::unique_ptr<Scene> SceneBuilder::build() {
    return std::make_unique<Scene>(std::move(_primitives), std::move(_lights), std::move(_camera));
}

} // namespace Scene
