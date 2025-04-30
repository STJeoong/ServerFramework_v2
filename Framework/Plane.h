#pragma once
#include "Vec3.h"
#include "LineSegment.h"
// Ax + By + Cz + k = 0
class Plane
{
public:
	Plane(const Vec3& a, const Vec3& b, const Vec3& c);
	Vec3 project(const Vec3& p) const;
	LineSegment project(const LineSegment& line) const;
	bool isOnPlane(const Vec3& p) const;
	bool isOnPlane(const LineSegment& line) const;
	const Vec3& normal() const { return _normal; }
private:
	Vec3 _normal;
	float _k;
};