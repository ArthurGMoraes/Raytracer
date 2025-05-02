#pragma once

#include "IPrimitive.hpp"
#include "ILight.hpp"
#include <string>
#include <vector>
#include <memory>


namespace Scene {

class SceneLoader {
public:
    static std::vector<std::unique_ptr<Primitives::IPrimitive>> 
        loadScene(const std::string& filename);
    static std::vector<std::unique_ptr<Light::ILight>> 
        loadLights(const std::string& filename);

};

}
