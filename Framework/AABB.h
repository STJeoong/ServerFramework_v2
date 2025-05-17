#pragma once
#include "Vec3.h"

class AABB
{
public:
	AABB() {}
	AABB(const Vec3& lo, const Vec3& hi);
	float outerArea() const;
	bool contains(const AABB& obj) const;
	bool overlaps(const AABB& obj) const;
	AABB operator+(const AABB& obj) const;
	AABB& operator+=(const Vec3& v);
	AABB operator+(const Vec3& v) const;
	AABB& operator-=(const Vec3& v);
	AABB operator-(const Vec3& v) const;
	const Vec3& lo() const;
	const Vec3& hi() const;
	void lo(const Vec3& newLow);
	void hi(const Vec3& newHigh);
private:
	Vec3 _lo;
	Vec3 _hi;
};