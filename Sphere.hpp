#pragma once
#include "Point3D.hpp"
#include "Vector3D.hpp"
#include "Ray.hpp"
namespace RayTracer {

class Sphere {
    public:
        Math::Point3D _center;
        double _radius;

        Sphere(const Math::Point3D& c, double r) 
            : _center(c), _radius(r) {};
    
        bool hits(const RayTracer::Ray& ray) const {
            Math::Vector3D oc = ray._origin - _center;
            double a = ray._direction.dot(ray._direction);
            double b = 2.0 * oc.dot(ray._direction);
            double c = oc.dot(oc) - _radius * _radius;
            double discriminant = b * b - 4 * a * c;
            return discriminant > 0;
        };
};
}