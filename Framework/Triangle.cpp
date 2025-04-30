#include "pch.h"
#include "Triangle.h"
#include "NavMesh.h"

bool Triangle::isConnected(const Triangle& t1, const Triangle& t2)
{
	int cnt = 0;
	const int* idxA = t1.idx();
	const int* idxB = t2.idx();
	for (int i = 0; i < 3; ++i)
		for (int j = 0; j < 3; ++j)
			if (idxA[i] == idxB[j])
				++cnt;
	return cnt >= 2;
}

Triangle::Triangle(NavMesh* nav, int a, int b, int c, int area) :
	_nav(nav), _idx{a, b, c}, _area(area), _plane(nav->verts()[a], nav->verts()[b], nav->verts()[c])
{
	const Vec3& va = nav->verts()[a];
	const Vec3& vb = nav->verts()[b];
	const Vec3& vc = nav->verts()[c];

	_barycenter = (va + vb + vc) / 3.0f;
}
bool Triangle::contains(const Vec3& p)
{
	if (!_plane.isOnPlane(p))
		return false;
	const Vec3& a = _nav->verts()[_idx[0]];
	const Vec3& b = _nav->verts()[_idx[1]];
	const Vec3& c = _nav->verts()[_idx[2]];

	Vec3 v1 = Vec3::cross(b - a, p - b);
	Vec3 v2 = Vec3::cross(c - a, p - c);
	Vec3 v3 = Vec3::cross(a - c, p - a);
	if (Vec3::dot(v1, _plane.normal()) < 0.0f)
		return false;
	if (Vec3::dot(v2, _plane.normal()) < 0.0f)
		return false;
	if (Vec3::dot(v3, _plane.normal()) < 0.0f)
		return false;
	return true;
}
void Triangle::addAdjecnt(int idx)
{
	_adjacent.push_back(idx);
}