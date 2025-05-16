#pragma once
#include <TJFMath.h>
#include "protocol.pb.h"
class Utils
{
public:
	static pVec3 vec3ToPVec3(const Vec3& v);
	static Vec3 pVec3ToVec3(const pVec3& v);
};