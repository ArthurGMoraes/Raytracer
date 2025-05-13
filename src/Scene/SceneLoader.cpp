#include "SceneLoader.hpp"
#include "PrimitiveFactory.hpp"
#include "Ambient.hpp"
#include "Directional.hpp"

#include <libconfig.h++>

namespace Scene {

std::vector<std::unique_ptr<Primitives::IPrimitive>> SceneLoader::loadScene(const std::string& filename) {
    libconfig::Config cfg;
    std::vector<std::unique_ptr<Primitives::IPrimitive>> primitives;

    try {
        cfg.readFile(filename.c_str());

        const libconfig::Setting& root = cfg.getRoot();
        const libconfig::Setting& prims = root["primitives"];

        for (int i = 0; i < prims.getLength(); ++i) {
            const libconfig::Setting& prim = prims[i];

            std::string type;
            if (!prim.lookupValue("type", type)) {
                throw std::runtime_error("Missing type for primitive at index " + std::to_string(i));
            }

            // Get position
            const libconfig::Setting& pos = prim["position"];
            double x, y, z;
            if (!pos.lookupValue("x", x) || !pos.lookupValue("y", y) || !pos.lookupValue("z", z)) {
                throw std::runtime_error("Missing position coordinates for primitive at index " + std::to_string(i));
            }
            Math::Point3D position(x, y, z);

            // Get parameters
            const libconfig::Setting& param = prim["param"];
            double px, py, pz;
            if (!param.lookupValue("x", px) || !param.lookupValue("y", py) || !param.lookupValue("z", pz)) {
                throw std::runtime_error("Missing param coordinates for primitive at index " + std::to_string(i));
            }
            Math::Vector3D param_vec(px, py, pz);

            // Get color
            const libconfig::Setting& col = prim["color"];
            double r, g, b;
            if (!col.lookupValue("r", r) || !col.lookupValue("g", g) || !col.lookupValue("b", b)) {
                throw std::runtime_error("Missing color values for primitive at index " + std::to_string(i));
            }
            Math::Vector3D color(r, g, b);

            primitives.push_back(Primitives::PrimitiveFactory::createPrimitive(type, position, param_vec, color));
        }
    } catch (const libconfig::FileIOException& e) {
        throw std::runtime_error("Failed to read scene file: " + filename);
    } catch (const libconfig::ParseException& e) {
        throw std::runtime_error("Parse error at " + std::string(e.getFile()) + ":" + std::to_string(e.getLine()) + " - " + e.getError());
    } catch (const libconfig::SettingException& e) {
        throw std::runtime_error("Setting error: " + std::string(e.what()));
    }

    return primitives;
}

std::vector<std::unique_ptr<Light::ILight>> SceneLoader::loadLights(const std::string& filename) {
    libconfig::Config cfg;
    std::vector<std::unique_ptr<Light::ILight>> lights;

    try {
        cfg.readFile(filename.c_str());
        const libconfig::Setting& root = cfg.getRoot();

        const libconfig::Setting& lightsSetting = root["lights"];

        // Load ambient light
        float ambientIntensity = 0.0f;
        if (lightsSetting.lookupValue("ambient", ambientIntensity)) {
            lights.push_back(std::make_unique<Light::Ambient>(ambientIntensity));
        }

        // Load directional lights
        if (lightsSetting.exists("directional")) {
            const libconfig::Setting& dirs = lightsSetting["directional"];
            for (int i = 0; i < dirs.getLength(); ++i) {
                const libconfig::Setting& light = dirs[i];
                float x, y, z;
                if (!light.lookupValue("x", x) || !light.lookupValue("y", y) || !light.lookupValue("z", z)) {
                    throw std::runtime_error("Missing direction for directional light at index " + std::to_string(i));
                }
                lights.push_back(std::make_unique<Light::Directional>(Math::Vector3D(x, y, z), 1.0f));
            }
        }

    } catch (const libconfig::FileIOException& e) {
        throw std::runtime_error("Failed to read scene file: " + filename);
    } catch (const libconfig::ParseException& e) {
        throw std::runtime_error("Parse error at " + std::string(e.getFile()) + ":" + std::to_string(e.getLine()) + " - " + e.getError());
    } catch (const libconfig::SettingException& e) {
        throw std::runtime_error("Setting error: " + std::string(e.what()));
    }

    return lights;
}


}