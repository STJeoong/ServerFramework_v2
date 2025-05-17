#include "Utils.h"

void Utils::writeInfo(const Object& obj, pObjInfo& info)
{
	info.set_id(obj.id());
	info.set_triidx(obj.triIdx());
	*info.mutable_pos() = Utils::vec3ToPVec3(obj.pos());
	*info.mutable_dest() = Utils::vec3ToPVec3(obj.dest());
	*info.mutable_forward() = Utils::vec3ToPVec3(obj.forward());
}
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