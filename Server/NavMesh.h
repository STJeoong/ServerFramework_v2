#pragma once
#include <vector>
#include <string>
#include <span>
#include "Math.h"

class NavMesh
{
public:
	NavMesh(const std::string& fileName);
	const std::vector<Vec3>& verts() const { return _verts; }
	const std::vector<Triangle>& tris() const { return _tris; }
	const std::vector<float>& costs() const { return _costs; }
	bool findPath(int startTri, const Vec3& start, int endTri, const Vec3& end, std::vector<Vec3>& path, std::vector<int>& pathTri);
private:
	void straighten(const std::vector<int>& pathTri, const Vec3& start, const Vec3& end, std::vector<Vec3>& path);
	void compress(std::vector<Vec3>& path, std::vector<int>& pathTri);
	void makeWayPoint(std::vector<Vec3>& path, const LineSegment& line, std::span<const int> pathTri);
	LineSegment calcBorder(const Triangle& a, const Triangle& b);
	void connectTriangles();

	std::vector<Vec3> _verts;
	std::vector<Triangle> _tris;
	std::vector<float> _costs;
};