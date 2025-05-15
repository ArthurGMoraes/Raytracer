// Scene/SceneDirector.cpp
#include "SceneDirector.hpp"
#include "PrimitiveFactory.hpp"
#include "Ambient.hpp"
#include "Directional.hpp"
#include "Rectangle3D.hpp"
#include <libconfig.h++>
#include <stdexcept>

namespace Scene {

void SceneDirector::constructFromFile(const std::string& filename, SceneBuilder& builder) {
    libconfig::Config cfg;
    cfg.readFile(filename.c_str());
    const auto& root = cfg.getRoot();

    if (!root.exists("camera"))
        throw std::runtime_error("Missing 'camera' section.");

    const auto& cam = root["camera"];
    double ox, oy, oz, fov;
    cam["position"].lookupValue("x", ox);
    cam["position"].lookupValue("y", oy);
    cam["position"].lookupValue("z", oz);
    cam.lookupValue("fieldOfView", fov);
    int width, height;
    cam["resolution"].lookupValue("width", width);
    cam["resolution"].lookupValue("height", height);

    Math::Point3D origin(ox, oy, oz);
    Math::Point3D screen_origin(-2, -2, -1);
    Math::Vector3D bottom(4, 0, 0);
    Math::Vector3D left(0, 4, 0);
    
    builder.setCamera(std::make_unique<Camera::Camera>(origin, RayTracer::Rectangle3D(screen_origin, bottom, left), width, height, fov));

    const auto& prims = root["primitives"];
    for (int i = 0; i < prims.getLength(); ++i) {
        const auto& prim = prims[i];

        std::string type;
        prim.lookupValue("type", type);

        const auto& pos = prim["position"];
        const auto& param = prim["param"];
        const auto& col = prim["color"];
        Math::Point3D position(pos["x"], pos["y"], pos["z"]);
        Math::Vector3D param_vec(param["x"], param["y"], param["z"]);
        Math::Vector3D color(col["r"], col["g"], col["b"]);

        Math::Vector3D rotation(0, 0, 0);
        if (prim.exists("rotation")) {
            const auto& rot = prim["rotation"];
            rotation = Math::Vector3D(rot["x"], rot["y"], rot["z"]);
        }

        builder.addPrimitive(
            Primitives::PrimitiveFactory::createPrimitive(type, position, param_vec, color, rotation)
        );
    }

    const auto& lights = root["lights"];
    float ambient = 0.0f;
    lights.lookupValue("ambient", ambient);
    builder.addLight(std::make_unique<Light::Ambient>(ambient));

    if (lights.exists("directional")) {
        const auto& dirs = lights["directional"];
        for (int i = 0; i < dirs.getLength(); ++i) {
            const auto& dir = dirs[i];
            float x = dir["x"], y = dir["y"], z = dir["z"];
            builder.addLight(std::make_unique<Light::Directional>(Math::Vector3D(x, y, z), 1.0f));
        }
    }
}

} // namespace Scene
