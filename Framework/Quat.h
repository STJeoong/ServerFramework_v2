#pragma once
#include "Vec3.h"
class Quat
{
public:
	Quat() = default;
	Quat(const Vec3& axis, float radian);
	Quat(const Vec3& euler);
	Quat& operator=(const Vec3& euler);
	Quat& operator=(const Quat& other);
	Quat& operator*=(const Quat& other);
	Quat operator*(const Quat& other) const;
	Quat operator*(const Vec3& vec) const;
	void conjugate();
	Quat conjugated() const;
	float s() const { return _s; }
	const Vec3& v() const { return _v; }
private:

	float _s = 1.0f;
	Vec3 _v = {};
};