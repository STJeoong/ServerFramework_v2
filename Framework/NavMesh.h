#pragma once
#include <vector>
#include <string>
#include <span>
#include "TJFMath.h"

class NavMesh
{
public:
	NavMesh(const std::string& fileName);
	const std::vector<Vec3>& verts() const { return _verts; }
	const std::vector<Triangle>& tris() const { return _tris; }
	const std::vector<float>& costs() const { return _costs; }
	bool findPath(int startTri, const Vec3& start, int endTri, const Vec3& end, std::vector<Vec3>& path, std::vector<int>& pathTri) const;
private:
	void ssfa(std::vector<Vec3>& path, const std::vector<int>& pathTri, const std::vector<std::pair<Vec3, Vec3>>& points, const Vec3& start, const Vec3& end) const;
	void compress(std::vector<Vec3>& path, std::vector<int>& pathTri) const;
	void makeWayPoint(std::vector<Vec3>& path, const LineSegment& line, std::span<const int> pathTri) const;
	LineSegment calcBorder(const Triangle& a, const Triangle& b) const;
	void calcLeftRight(const Triangle& a, const Triangle& b, Vec3& left, Vec3& right) const;
	void connectTriangles();

	std::vector<Vec3> _verts;
	std::vector<Triangle> _tris;
	std::vector<float> _costs;
};