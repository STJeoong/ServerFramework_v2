#pragma once
#include "Vec3.h"
class LineSegment
{
public:
	static bool isParallel(const LineSegment& a, const LineSegment& b);
	static bool isIntersect(const LineSegment& a, const LineSegment& b);
	
public:
	LineSegment(const Vec3& from, const Vec3& to);
	const Vec3& supportPoint(const Vec3& dir) const;
	Vec3 closestPoint(const LineSegment& other);
	const Vec3& from() const { return _from; }
	const Vec3& to() const { return _to; }
	const Vec3& dir() const { return _dir; }

private:
	Vec3 _from;
	Vec3 _to;
	Vec3 _dir;
};