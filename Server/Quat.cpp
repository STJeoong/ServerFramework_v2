#include "Quat.h"
#include <cmath>


#pragma region public
Quat::Quat(const Vec3& axis, float radian)
{
	_s = cos(radian / 2.0f);
	_v = axis * sin(radian / 2.0f);
}
Quat::Quat(const Vec3& euler)
{
	float cr = cos(euler.x * 0.5f);
	float sr = sin(euler.x * 0.5f);
	float cp = cos(euler.y * 0.5f);
	float sp = sin(euler.y * 0.5f);
	float cy = cos(euler.z * 0.5f);
	float sy = sin(euler.z * 0.5f);

	_s = cr * cp * cy + sr * sp * sy;
	_v = { sr * cp * cy - cr * sp * sy , cr * sp * cy + sr * cp * sy, cr * cp * sy - sr * sp * cy };
}
Quat& Quat::operator=(const Vec3& euler)
{
	*this = Quat(euler);
	return *this;
}
Quat& Quat::operator=(const Quat& other)
{
	_s = other._s;
	_v = other._v;
	return *this;
}
Quat& Quat::operator*=(const Quat& other)
{
	*this = other * (*this);
	return *this;
}
Quat Quat::operator*(const Quat& other) const
{
	Quat ret;
	float w1 = _s, w2 = other._s;
	const Vec3& v1 = _v, v2 = other._v;
	ret._s = w1 * w2 - Vec3::dot(v1, v2);
	ret._v = w1 * v2 + w2 * v1 + Vec3::cross(v1, v2);
	return ret;
}
Quat Quat::operator*(const Vec3& vec) const
{
	Quat temp;
	temp._s = 0.0f;
	temp._v = vec;
	return (*this) * temp;
}
void Quat::conjugate()
{
	_v *= -1.0f;
}
Quat Quat::conjugated() const
{
	Quat ret = *this;
	ret.conjugate();
	return ret;
}
#pragma endregion