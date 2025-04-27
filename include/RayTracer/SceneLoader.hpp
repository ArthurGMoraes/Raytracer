#pragma once

#include "IPrimitive.hpp"

#include <string>
#include <vector>
#include <memory>


namespace RayTracer {

class SceneLoader {
public:
    static std::vector<std::unique_ptr<IPrimitive>> 
        loadScene(const std::string& filename);
};

}
