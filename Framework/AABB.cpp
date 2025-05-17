#include "pch.h"
#include "AABB.h"

#pragma region public
AABB::AABB(const Vec3& lo, const Vec3& hi) : _lo(lo), _hi(hi) {}
float AABB::outerArea() const { Vec3 size = _hi - _lo; return 2 * (size.x * size.y + size.x * size.z + size.y * size.z); }
bool AABB::contains(const AABB& obj) const
{
	return _lo.x <= obj._lo.x && _lo.y <= obj._lo.y && _lo.z <= obj._lo.z &&
		_hi.x >= obj._hi.x && _hi.y >= obj._hi.y && _hi.z >= obj._hi.z;
}
bool AABB::overlaps(const AABB& obj) const
{
	if (_hi.x < obj._lo.x || _lo.x > obj._hi.x) return false;
	if (_hi.y < obj._lo.y || _lo.y > obj._hi.y) return false;
	if (_hi.z < obj._lo.z || _lo.z > obj._hi.z) return false;
	return true;
}
AABB AABB::operator+(const AABB& obj) const
{
	Vec3 lo{ std::min(_lo.x, obj._lo.x), std::min(_lo.y, obj._lo.y), std::min(_lo.z, obj._lo.z) };
	Vec3 hi{ std::max(_hi.x, obj._hi.x), std::max(_hi.y, obj._hi.y), std::max(_hi.z, obj._hi.z) };
	return AABB(lo, hi);
}
AABB& AABB::operator+=(const Vec3& v)
{
	if (v.x >= 0.0f) _hi.x += v.x;
	else _lo.x += v.x;
	if (v.y >= 0.0f) _hi.y += v.y;
	else _lo.y += v.y;
	if (v.z >= 0.0f) _hi.z += v.z;
	else _lo.z += v.z;
	return *this;
}
AABB AABB::operator+(const Vec3& v) const { AABB ret = *this; ret += v; return ret; }
AABB& AABB::operator-=(const Vec3& v) { *this += v * -1.0f; return *this; }
AABB AABB::operator-(const Vec3& v) const { AABB ret = *this; ret -= v; return ret; }
const Vec3& AABB::lo() const { return _lo; }
const Vec3& AABB::hi() const { return _hi; }
void AABB::lo(const Vec3& newLow) { _lo = newLow; }
void AABB::hi(const Vec3& newHigh) { _hi = newHigh; }
#pragma endregion

#pragma region private
#pragma endregion