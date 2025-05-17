#pragma once
#include "Vec3.h"
struct AABBDefine
{
	int layer = 0;
	Vec3 offset;
	Vec3 halfSize;
};