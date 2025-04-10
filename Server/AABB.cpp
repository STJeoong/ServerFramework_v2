#include "AABB.h"
#include <utility>


bool AABB::contains(const AABB& other) const
{
	return _lo.x <= other._lo.x && _lo.y <= other._lo.y && _lo.z <= other._lo.z &&
		_hi.x >= other._hi.x && _hi.y >= other._hi.y && _hi.z >= other._hi.z;
}
bool AABB::overlaps(const AABB& other) const
{
	if (_hi.x < other._lo.x || _lo.x > other._hi.x) return false;
	if (_hi.y < other._lo.y || _lo.y > other._hi.y) return false;
	if (_hi.z < other._lo.z || _lo.z > other._hi.z) return false;
	return true;
}
AABB AABB::operator+(const AABB& other) const
{
	Point3 lo = { std::min(_lo.x, other._lo.x), std::min(_lo.y, other._lo.y), std::min(_lo.z, other._lo.z) };
	Point3 hi = { std::max(_hi.x, other._hi.x), std::max(_hi.y, other._hi.y), std::max(_hi.z, other._hi.z) };
	return { lo,hi };
}