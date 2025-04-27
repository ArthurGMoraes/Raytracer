#pragma once
#include "Point3D.hpp"
#include "Vector3D.hpp"
#include "Rectangle3D.hpp"
#include "Ray.hpp"

namespace RayTracer {
class Camera {
    public: 
    Math::Point3D origin;
    Rectangle3D screen;
    Camera();
    Camera(const RayTracer::Rectangle3D& screen);
    Camera(const Camera& other);
    Camera& operator=(const Camera& other);
    ~Camera();

    Ray ray(double u, double v) const;
};
}