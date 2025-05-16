#include "Utils.h"

pVec3 Utils::vec3ToPVec3(const Vec3& v)
{
	pVec3 ret = {};
	ret.set_x(v.x);
	ret.set_y(v.y);
	ret.set_z(v.z);
	return ret;
}
Vec3 Utils::pVec3ToVec3(const pVec3& v)
{
	Vec3 ret = {};
	ret.x = v.x();
	ret.y = v.y();
	ret.z = v.z();
	return ret;
}