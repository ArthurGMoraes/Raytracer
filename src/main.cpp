#include "SceneBuilder.hpp"
#include "SceneDirector.hpp"
#include "Scene.hpp"
#include "Ray.hpp"
#include "Vector3D.hpp"
#include "Point3D.hpp"

#include <iostream>
#include <vector>
#include <memory>
#include <algorithm>

void write_color(const Math::Vector3D& color) {
    int ir = static_cast<int>(255.999 * std::clamp(color._x, 0.0, 1.0));
    int ig = static_cast<int>(255.999 * std::clamp(color._y, 0.0, 1.0));
    int ib = static_cast<int>(255.999 * std::clamp(color._z, 0.0, 1.0));
    std::cout << ir << " " << ig << " " << ib << "\n";
}

Math::Vector3D normalize(const Math::Vector3D& v) {
    double len = v.length();
    return (len > 0) ? (v / len) : Math::Vector3D(0, 0, 0);
}

int main() {


    // Create builder and use director to build scene from config
    Scene::SceneBuilder builder;
    try {
        Scene::SceneDirector::constructFromFile("scenes/demo.cfg", builder);
    } catch (const std::exception& e) {
        std::cerr << "Scene loading error: " << e.what() << std::endl;
        return 84;
    }

    std::unique_ptr<Scene::Scene> scene = builder.build();

    const Camera::Camera& cam = scene->getCamera();
    const auto& primitives = scene->getPrimitives();
    const auto& lights = scene->getLights();

    const int image_width = cam.width;
    const int image_height = cam.height;

    // Process lights
    double ambient_total = 0.0;
    std::vector<Math::Vector3D> directional_dirs;

    for (const auto& light : lights) {
        switch (light->getType()) {
            case Light::ILight::Type::Ambient:
                ambient_total += light->getIntensity();
                break;
            case Light::ILight::Type::Directional:
                directional_dirs.push_back(normalize(light->getDirection()));
                break;
        }
    }

    // PPM Header
    std::cout << "P3\n" << image_width << " " << image_height << "\n255\n";

    // Render Loop
    for (int j = image_height - 1; j >= 0; --j) {
        for (int i = 0; i < image_width; ++i) {
            double u = static_cast<double>(i) / (image_width - 1);
            double v = static_cast<double>(j) / (image_height - 1);

            RayTracer::Ray r = cam.ray(u, v);

            double closest_t = 1e30;
            const Primitives::IPrimitive* hit_object = nullptr;

            for (const auto& primitive : primitives) {
                double t = 0;
                if (primitive->hits(r, t) && t < closest_t) {
                    closest_t = t;
                    hit_object = primitive.get();
                }
            }

            if (hit_object) {
                Math::Point3D hit_point = r._origin + r._direction * closest_t;
                Math::Vector3D normal = normalize(hit_object->getNormalAt(hit_point));

                double brightness = ambient_total;
                for (const auto& dir : directional_dirs) {
                    // Shadow
                    Math::Vector3D light_dir = -dir;
                    Math::Point3D shadow_origin = hit_point + normal * 1e-4;
                    RayTracer::Ray shadow_ray(shadow_origin, light_dir);

                    bool in_shadow = false;
                    for (const auto& primitive : primitives) {
                        double t_shadow = 0;
                        if (primitive->hits(shadow_ray, t_shadow)) {
                            in_shadow = true;
                            break;
                        }
                    }
                    if (!in_shadow) {
                        brightness += std::max(0.0, normal.dot(-dir));
                    }
                }

                brightness = std::clamp(brightness, 0.0, 1.0);
                Math::Vector3D color = hit_object->getColor() * brightness;
                write_color(color);
            } else {
                write_color(Math::Vector3D(0.5, 0.7, 1.0)); // sky blue
            }
        }
        std::cout << "\n";
    }

    return 0;
}
