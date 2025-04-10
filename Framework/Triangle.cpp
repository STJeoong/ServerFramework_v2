#include "Triangle.h"


#pragma region public
Triangle::Triangle(const Point3& a, const Point3& b, const Point3& c)
{
	_v[0] = a;
	_v[1] = b;
	_v[2] = c;

	Vec3 v1 = b - a;
	Vec3 v2 = c - a;
	_normal = Vec3::cross(v1, v2);
	_normal.normalize();
}
#pragma endregion

