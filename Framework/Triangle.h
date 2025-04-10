#pragma once
#include "Vec3.h"
class Triangle
{
public:
	Triangle(const Point3& a, const Point3& b, const Point3& c);
private:

	Point3 _v[3];
	Vec3 _normal;
};