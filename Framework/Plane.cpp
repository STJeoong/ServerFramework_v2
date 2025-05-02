#include "pch.h"
#include "Plane.h"
#include "TJFMathEnums.h"

Plane::Plane(const Vec3& a, const Vec3& b, const Vec3& c)
{
	_normal = Vec3::cross(b - a, c - b);
	_k = -a.x * _normal.x - a.y * _normal.y - a.z * _normal.z;
}
Vec3 Plane::project(const Vec3& p) const
{
	return p - _normal * ((Vec3::dot(_normal, p) + _k) / _normal.squaredLen());
}
LineSegment Plane::project(const LineSegment& line) const
{
	Vec3 from = this->project(line.from());
	Vec3 to = this->project(line.to());
	return { from,to };
}
bool Plane::isOnPlane(const Vec3& p) const
{
	float val = std::abs(p.x * _normal.x + p.y * _normal.y + p.z * _normal.z + _k);
	return val <= EPSILON;
}
bool Plane::isOnPlane(const LineSegment& line) const
{
	return this->isOnPlane(line.from()) && this->isOnPlane(line.to());
}