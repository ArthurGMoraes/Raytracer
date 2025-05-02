#include "Camera.hpp"
#include "Sphere.hpp"
#include "Plane.hpp"
#include "Ray.hpp"
#include "Point3D.hpp"
#include "Vector3D.hpp"
#include "IPrimitive.hpp"
#include "PrimitiveFactory.hpp"
#include "SceneLoader.hpp"
#include "Ambient.hpp"
#include "Directional.hpp"
#include "ILight.hpp"
#include "Rectangle3D.hpp"

#include <iostream>
#include <vector>
#include <memory>
#include <algorithm>
#include <tuple> 

void write_color(const Math::Vector3D& color) {
    int ir = static_cast<int>(255.999 * std::clamp(color._x, 0.0, 1.0));
    int ig = static_cast<int>(255.999 * std::clamp(color._y, 0.0, 1.0));
    int ib = static_cast<int>(255.999 * std::clamp(color._z, 0.0, 1.0));
    std::cout << ir << " " << ig << " " << ib << "\n";
}

Math::Vector3D normalize(const Math::Vector3D& v) {
    double len = v.length();
    return (len > 0) ? (v / len) : v;
}

int main()
{
    const int image_width = 400;
    const int image_height = 400;

    Math::Point3D screen_origin(-2, -2, -1);
    Math::Vector3D screen_bottom(4, 0, 0); // right 4 units
    Math::Vector3D screen_left(0, 4, 0);   // up 4 units

    RayTracer::Rectangle3D screen(screen_origin, screen_bottom, screen_left);
    Camera::Camera cam(screen);

    auto primitives = Scene::SceneLoader::loadScene("scenes/demo.cfg");
    auto lights = Scene::SceneLoader::loadLights("scenes/demo.cfg");

    // Extract ambient and directional lights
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
            double u = double(i) / (image_width - 1);
            double v = double(j) / (image_height - 1);

            RayTracer::Ray r = cam.ray(u, v);

            double closest_t = 1e30;
            Primitives::IPrimitive* hit_object = nullptr;

            for (auto& primitive : primitives) {
                double t = 0;
                if (primitive->hits(r, t) && t < closest_t) {
                    closest_t = t;
                    hit_object = primitive.get();
                }
            }

            if (hit_object) {
                Math::Point3D hit_point = r._origin + r._direction * closest_t;
                Math::Vector3D normal = hit_object->getNormalAt(hit_point);
                normal = normalize(normal);

                double brightness = ambient_total;

                for (const auto& dir : directional_dirs) {
                    brightness += std::max(0.0, normal.dot(-dir));
                }

                brightness = std::clamp(brightness, 0.0, 1.0);

                Math::Vector3D color = hit_object->getColor() * brightness;
                write_color(color);
            } else {
                // Background color
                write_color(Math::Vector3D(0.5, 0.7, 1.0));
            }
        }
        std::cout << "\n";
    }

    return 0;
}
