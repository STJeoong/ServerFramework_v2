#pragma once
#include <string>
#include <vector>
#include "Vec3.h"
#include "Triangle.h"
class InputGeom
{
public:
	void load(const std::string& fileName);
	const std::vector<Vec3>& vertices() const { return _vertices; }
	const std::vector<Triangle>& tris() const { return _tris; }
	const Vec3& bMin() const { return _bMin; }
	const Vec3& bMax() const { return _bMax; }
private:
	std::vector<Vec3> _vertices;
	std::vector<Triangle> _tris;
	Vec3 _bMin;
	Vec3 _bMax;
};