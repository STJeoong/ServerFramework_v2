#include "LineSegment.h"
#include "TJFEnums.h"
#include <stdexcept>
#include <algorithm>

bool LineSegment::isParallel(const LineSegment& a, const LineSegment& b)
{
	return Vec3::cross(a._dir, b._dir).squaredLen() < SQR_EPSILON;
}

bool LineSegment::isIntersect(const LineSegment& a, const LineSegment& b)
{
	float denom = Vec3::cross(a._dir, b._dir).squaredLen();
	if (denom < SQR_EPSILON)
		return false;
	float s = Vec3::dot(Vec3::cross(b._from - a._from, b._dir), Vec3::cross(a._dir, b._dir)) / denom;
	float t = Vec3::dot(Vec3::cross(a._from - b._from, a._dir), Vec3::cross(b._dir, a._dir)) / denom;
	if (s < 0.0f || s > 1.0f || t < 0.0f || t > 1.0f)
		return false;
	return true;
}



LineSegment::LineSegment(const Vec3& from, const Vec3& to) : _from(from), _to(to), _dir(to - from) {}
const Vec3& LineSegment::supportPoint(const Vec3& dir) const
{
	if (Vec3::dot(_dir, dir) > 0)
		return _to;
	return _from;
}
Vec3 LineSegment::closestPoint(const LineSegment& other)
{
	Vec3 ret = {};
	float denom = Vec3::cross(_dir, other._dir).squaredLen();
	if (denom < SQR_EPSILON)
		throw std::runtime_error("trying to find the closest point of parallel lines");
	float s = Vec3::dot(Vec3::cross(other._from - _from, other._dir), Vec3::cross(_dir, other._dir)) / denom;
	s = std::clamp(s, 0.0f, 1.0f);
	return _from + _dir * s;
}