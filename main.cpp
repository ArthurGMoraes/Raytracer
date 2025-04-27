#include "Camera.hpp"
#include "Sphere.hpp"
#include "Ray.hpp"
#include "Point3D.hpp"
#include "Vector3D.hpp"
#include <iostream>

void write_color(const Math::Vector3D& color) {
    int ir = static_cast<int>(255.999 * color._x);
    int ig = static_cast<int>(255.999 * color._y);
    int ib = static_cast<int>(255.999 * color._z);
    std::cout << ir << " " << ig << " " << ib << "\n";
}


int main()
{
    const int image_width = 400;
    const int image_height = 400;

    Math::Point3D screen_origin(-2, -2, -1);
    Math::Vector3D screen_bottom(4, 0, 0); // right 4 units
    Math::Vector3D screen_left(0, 4, 0);   // up 4 units

    RayTracer::Rectangle3D screen(screen_origin, screen_bottom, screen_left);

    RayTracer::Camera cam(screen);

    RayTracer::Sphere s(Math::Point3D(0, 0, -1), 0.5);
    std::cout << "P3\n" << image_width << " " << image_height << "\n255\n";

    for (int j = image_height - 1; j >= 0; --j) { // Y axis (rows)
        for (int i = 0; i < image_width; ++i) { // X axis (columns)
            double u = double(i) / (image_width - 1);
            double v = double(j) / (image_height - 1);

            RayTracer::Ray r = cam.ray(u,v);

            if (s.hits(r)) {
                write_color(Math::Vector3D(1.0, 0.0, 0.0)); // RED for hit
            } 
            else {
                write_color(Math::Vector3D(0.5, 0.7, 1.0)); // LIGHT BLUE for miss
            }
        }
        std::cout << "\n";
    }

    return 0;
}
