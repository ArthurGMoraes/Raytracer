#pragma once
#include "Vector3D.hpp"

namespace Math {

class Point3D {
public:
    double _x;
    double _y;
    double _z;

    Point3D() = default;
    Point3D(double x, double y, double z);

    Point3D operator+(const Vector3D& vec) const;
    Point3D operator-(const Vector3D& vec) const;
    Point3D& operator+=(const Vector3D& vec);
    Point3D& operator-=(const Vector3D& vec);

};
template<typename P1, typename P2>
Vector3D operator-(const P1& p1, const P2& p2);


} // namespace Math
