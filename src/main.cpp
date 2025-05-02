#include "Camera.hpp"
#include "Sphere.hpp"
#include "Plane.hpp"
#include "Ray.hpp"
#include "Point3D.hpp"
#include "Vector3D.hpp"
#include "IPrimitive.hpp"
#include "PrimitiveFactory.hpp"
#include "SceneLoader.hpp"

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
    return v / len;
}

int main()
{
    const int image_width = 400;
    const int image_height = 400;

    const double ambient_light = 0.2;
    //const Math::Vector3D light_dir = normalize(Math::Vector3D(-1, -1, -1));

    Math::Point3D screen_origin(-2, -2, -1);
    Math::Vector3D screen_bottom(4, 0, 0); // right 4 units
    Math::Vector3D screen_left(0, 4, 0);   // up 4 units

    RayTracer::Rectangle3D screen(screen_origin, screen_bottom, screen_left);
    RayTracer::Camera cam(screen);


    std::vector<std::unique_ptr<RayTracer::IPrimitive>> primitives = 
        RayTracer::SceneLoader::loadScene("scenes/demo.cfg");

    // PPM Header
    std::cout << "P3\n" << image_width << " " << image_height << "\n255\n";

    // Render Loop
    for (int j = image_height - 1; j >= 0; --j) { // Y axis (rows)
        for (int i = 0; i < image_width; ++i) { // X axis (columns)
            double u = double(i) / (image_width - 1);
            double v = double(j) / (image_height - 1);

            RayTracer::Ray r = cam.ray(u, v);

            double closest_t = 1e30; // Huge number (infinity)
            std::unique_ptr<RayTracer::IPrimitive>* hit_object = nullptr;

            for (auto& primitive : primitives) {
                double t = 0;
                if (primitive->hits(r, t) && t < closest_t) {
                    closest_t = t;
                    hit_object = &primitive; // store a pointer to the unique_ptr, still safe
                }
            }


            if (hit_object) {
                Math::Point3D hit_point = r._origin + r._direction * closest_t;
                Math::Vector3D normal = (*hit_object)->getNormalAt(hit_point);
                
                //Shadow ray
                Math::Vector3D light_dir = normalize(Math::Vector3D(-1, -1, -1));
                Math::Point3D shadow_origin = hit_point + normal * 1e-4;
                RayTracer::Ray shadow_ray(shadow_origin, -light_dir);

                bool in_shadow = false;
                for (auto& obj : primitives) {
                    double shadow_t = 0;
                    if (obj->hits(shadow_ray, shadow_t)) {
                        in_shadow = true;
                        break;
                    }
                }
                
                double brightness = ambient_light;
                if (!in_shadow) {
                    brightness += std::max(0.0, normal.dot(-light_dir));
                }
                brightness = std::clamp(brightness, 0.0, 1.0);

                Math::Vector3D color = (*hit_object)->getColor() * brightness;
                write_color(color);
            }
            else {
                // Background color (sky blue)
                write_color(Math::Vector3D(0.5, 0.7, 1.0));
            }
        }
        std::cout << "\n";
    }

    return 0;
}
