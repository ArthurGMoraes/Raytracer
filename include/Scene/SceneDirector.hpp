// Scene/SceneDirector.hpp
#pragma once

#include "SceneBuilder.hpp"
#include <string>

namespace Scene {

    class SceneDirector {
    public:
        static void constructFromFile(const std::string& filename, SceneBuilder& builder);
    };

} // namespace Scene
