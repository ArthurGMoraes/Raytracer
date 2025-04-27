#pragma once
#include "Vector3D.hpp"
#include "Point3D.hpp"

namespace RayTracer {
class Ray {
    public:
    Math::Point3D _origin;
    Math::Vector3D _direction;
    
    Ray() = default;
    Ray(const Math::Point3D& o, const Math::Vector3D& d): _origin(o), _direction(d){};
    
};
}
