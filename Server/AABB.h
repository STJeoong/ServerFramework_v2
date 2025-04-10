#pragma once
#include "Vec3.h"

class AABB
{
public:
	AABB() = default;
	AABB(const Point3& lo, const Point3& hi) : _lo(lo), _hi(hi) {}
	bool contains(const AABB& other) const;
	bool overlaps(const AABB& other) const;
	AABB operator+(const AABB& other) const;

private:

	Point3 _lo;
	Point3 _hi;
};