#include <iostream>

namespace Math {
class Vector3D {
    public: 
        double _x, _y, _z;

        Vector3D() = default;
        Vector3D(double x, double y, double z);
        double length() const;
        double dot(const Vector3D& vec) const;

        Vector3D operator+ (Vector3D const& vec) const;
        Vector3D& operator+= (Vector3D const& vec);
        Vector3D operator- (Vector3D const& vec) const;
        Vector3D& operator-= (Vector3D const& vec);
        Vector3D operator* (Vector3D const& vec) const;
        Vector3D& operator*=(const Vector3D& vec);
        Vector3D operator/(const Vector3D& vec) const;
        Vector3D& operator/=(const Vector3D& vec);

        Vector3D operator* (double scalar) const;
        Vector3D& operator*= (double scalar);
        Vector3D operator/ (double scalar) const;
        Vector3D& operator/= (double scalar);

};
}