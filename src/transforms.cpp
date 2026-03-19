#include "transforms.h"

#include "CGL/matrix3x3.h"
#include "CGL/vector2D.h"
#include "CGL/vector3D.h"

namespace CGL {

Vector2D operator*(const Matrix3x3 &m, const Vector2D &v) {
	Vector3D mv = m * Vector3D(v.x, v.y, 1);
	return Vector2D(mv.x / mv.z, mv.y / mv.z);
}

// 平移
Matrix3x3 translate(float dx, float dy) {
    Matrix3x3 m = Matrix3x3::identity();
    m(0, 2) = dx;
    m(1, 2) = dy;
    return m;
}
// 缩放
Matrix3x3 scale(float sx, float sy) {
    Matrix3x3 m = Matrix3x3::identity();
    m(0, 0) = sx;
    m(1, 1) = sy;
    return m;
}

// 旋转（角度是弧度）
Matrix3x3 rotate(float deg) {
    Matrix3x3 m = Matrix3x3::identity();
    float rad = radians(deg);   // 或者 deg * M_PI / 180
    float c = cos(rad);
    float s = sin(rad);
    m(0, 0) = c;  m(0, 1) = -s;
    m(1, 0) = s;  m(1, 1) =  c;
    return m;
}
}
