#pragma once
#include "Point3D.hpp"
#include "Vector3D.hpp"
#include "Rectangle3D.hpp"
#include "Ray.hpp"

namespace Camera {
class Camera {
    public: 
    Math::Point3D origin;
    RayTracer::Rectangle3D screen;
    int width, height;
    double fov;

    Camera();
    Camera(const Math::Point3D& origin, const RayTracer::Rectangle3D& screen, int width, int height, double fov); // New constructor
    Camera(const RayTracer::Rectangle3D& screen);
    Camera(const Camera& other);
    Camera& operator=(const Camera& other);
    ~Camera();

    RayTracer::Ray ray(double u, double v) const;
};
}