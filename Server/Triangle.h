#pragma once
#include <vector>
#include "Vec3.h"
#include "Plane.h"
class NavMesh;
class Triangle
{
public:
	static bool isConnected(const Triangle& t1, const Triangle& t2);

public:
	Triangle(NavMesh* nav, int a, int b, int c, int area);
	bool contains(const Vec3& p);
	void addAdjecnt(int idx);
	const std::vector<int>& adjacent() const { return _adjacent; }
	const Vec3& barycenter() const { return _barycenter; }
	const Plane& plane() const { return _plane; }
	int area() const { return _area; }
	const int* idx() const { return _idx; }
private:
	NavMesh* _nav = nullptr;
	const int _idx[3] = {};
	int _area;
	Vec3 _barycenter;
	Plane _plane;
	std::vector<int> _adjacent;
};

