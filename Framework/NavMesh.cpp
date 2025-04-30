#include "NavMesh.h"
#include <fstream>
#include <format>
#include <span>
#include <queue>
#include "TJFEnums.h"


#pragma region public
NavMesh::NavMesh(const std::string& fileName)
{
	std::ifstream fstream(fileName);
	if (!fstream.is_open())
		throw std::runtime_error(std::format("file doesnt exist [{}]", fileName));
	int vCnt, tCnt, cCnt;
	fstream >> vCnt;
	for (int i = 0; i < vCnt; ++i)
	{
		float x, y, z;
		fstream >> x >> y >> z;
		_verts.push_back({ x,y,z });
	}
	fstream >> tCnt;
	for (int i = 0; i < tCnt; ++i)
	{
		int a, b, c, area;
		fstream >> a >> b >> c >> area;
		_tris.push_back({ this,a,b,c,area });
	}
	fstream >> cCnt;
	for (int i = 0; i < cCnt; ++i)
	{
		float cost;
		fstream >> cost;
		_costs.push_back(cost);
	}
	this->connectTriangles();
}
bool NavMesh::findPath(int startTri, const Vec3& start, int endTri, const Vec3& end, std::vector<Vec3>& path, std::vector<int>& pathTri)
{
	if (startTri == endTri)
	{
		path = { start,end };
		pathTri = { startTri };
		return true;
	}
	path.clear();
	pathTri.clear();
	std::vector<float> costs(_tris.size(), 1000000000.0f);
	std::vector<int> trace(_tris.size(), -1);
	std::priority_queue<std::tuple<float, float, int>, std::vector<std::tuple<float, float, int>>, std::greater<>> pq;

	costs[startTri] = 0.0f;
	pq.push({ 0.0f,0.0f,startTri });
	while (!pq.empty())
	{
		auto [F, G, idx] = pq.top();
		pq.pop();
		if (idx == endTri)
			break;
		const Triangle& from = _tris[idx];
		const std::vector<int>& adjacent = from.adjacent();
		for (int i = 0; i < adjacent.size(); ++i)
		{
			const Triangle& to = _tris[adjacent[i]];
			float cost = _costs[to.area()];
			float h = (to.barycenter() - end).squaredLen();
			float g = G;
			if (idx == startTri)
				g += (start - to.barycenter()).squaredLen() * cost;
			else
				g += (from.barycenter() - to.barycenter()).squaredLen() * cost;
			float f = g + h;
			if (f < costs[adjacent[i]])
			{
				costs[adjacent[i]] = f;
				pq.push({ f,g,adjacent[i] });
				trace[adjacent[i]] = idx;
			}
		}
	}
	if (trace[endTri] == -1)
		return false;

	pathTri.push_back(endTri);
	int idx = trace[endTri];
	while (idx != startTri)
	{
		pathTri.push_back(idx);
		idx = trace[idx];
	}
	pathTri.push_back(startTri);
	std::reverse(pathTri.begin(), pathTri.end());
	std::vector<std::pair<Vec3, Vec3>> points;
	for (int i = 0; i < pathTri.size() - 1; ++i)
	{
		Vec3 left, right;
		this->calcLeftRight(_tris[pathTri[i]], _tris[pathTri[i + 1]], left, right);
		points.push_back({ left,right });
	}
	points.push_back({ end, end });
	this->ssfa(path, pathTri, points, start, end);
	this->compress(path, pathTri);
	return true;
}
#pragma endregion



#pragma region private
void NavMesh::ssfa(std::vector<Vec3>& path, const std::vector<int>& pathTri, const std::vector<std::pair<Vec3, Vec3>>& points, const Vec3& start, const Vec3& end)
{
	path.push_back(start);
	Vec3 cur = start;
	auto [left, right] = points[0];
	int idx = 0, leftIdx = 0, rightIdx = 0;
	for (int i = 1; i < points.size(); ++i)
	{
		Vec3 normal = Vec3::cross(right - cur, left - cur);
		auto [newLeft, newRight] = points[i];
		Vec3 cnl = newLeft - cur;
		Vec3 cnr = newRight - cur;
		Vec3 cl = left - cur;
		Vec3 cr = right - cur;
		Vec3 cnrr = Vec3::cross(cnr, cr);
		Vec3 cnll = Vec3::cross(cnl, cl);
		Vec3 cnrl = Vec3::cross(cnr, cl);
		Vec3 cnlr = Vec3::cross(cnl, cr);
		bool leftChanged = false, rightChanged = false;
		bool rightEq = (right - newRight).squaredLen() <= SQR_EPSILON;
		bool leftEq = (left - newLeft).squaredLen() <= SQR_EPSILON;
		if (rightEq || Vec3::dot(normal, cnrr) <= 0.0f)
		{
			right = newRight;
			rightChanged = true;
			rightIdx = i;
		}
		if (leftEq || Vec3::dot(normal, cnll) >= 0.0f)
		{
			left = newLeft;
			leftChanged = true;
			leftIdx = i;
		}
		if (!leftChanged && !rightChanged)
			continue;

		if (rightChanged && !rightEq && Vec3::dot(normal, cnrl) < 0.0f) // right over left check
		{
			this->makeWayPoint(path, { cur, left }, { pathTri.begin() + idx, pathTri.begin() + leftIdx + 2 });
			cur = left;
			++leftIdx;
			idx = i = rightIdx = leftIdx;
			std::tie(left, right) = points[i];
		}
		else if (leftChanged && !leftEq && Vec3::dot(normal, cnlr) > 0.0f) // left over right check
		{
			this->makeWayPoint(path, { cur, right }, { pathTri.begin() + idx, pathTri.begin() + rightIdx + 2 });
			cur = right;
			++rightIdx;
			idx = i = leftIdx = rightIdx;
			std::tie(left, right) = points[i];
		}
	}
	this->makeWayPoint(path, { cur,end }, { pathTri.begin() + idx, pathTri.end() });
	path.push_back(end);
}
void NavMesh::compress(std::vector<Vec3>& path, std::vector<int>& pathTri)
{
	auto pathIt = path.begin();
	auto triIt = pathTri.begin();
	while (pathIt != path.end())
	{
		if (*pathIt == *(pathIt + 1))
		{
			pathIt = path.erase(pathIt);
			triIt = pathTri.erase(triIt);
		}
		else
		{
			++pathIt;
			++triIt;
		}
	}
}
void NavMesh::makeWayPoint(std::vector<Vec3>& path, const LineSegment& line, std::span<const int> pathTri)
{
	for (int i = 0; i < pathTri.size() - 1; ++i)
	{
		const Triangle& ta = _tris[pathTri[i]];
		const Triangle& tb = _tris[pathTri[i + 1]];
		const Plane& pa = ta.plane();
		const Plane& pb = tb.plane();
		LineSegment border = this->calcBorder(ta, tb);
		LineSegment projectedLine = line;
		if (!pa.isOnPlane(line) && !pb.isOnPlane(line))
			projectedLine = pa.project(line);
		if (LineSegment::isParallel(projectedLine, border))
			path.push_back(border.supportPoint(projectedLine.dir()));
		else
			path.push_back(border.closestPoint(projectedLine));
	}
}
LineSegment NavMesh::calcBorder(const Triangle& a, const Triangle& b)
{
	Vec3 v[2];
	int idx = 0;
	const int* idxA = a.idx();
	const int* idxB = b.idx();
	for (int i = 0; i < 3; ++i)
		for (int j = 0; j < 3; ++j)
			if (idxA[i] == idxB[j])
				v[idx++] = _verts[idxA[i]];
	return { v[0], v[1] };
}
void NavMesh::calcLeftRight(const Triangle& a, const Triangle& b, Vec3& left, Vec3& right)
{
	LineSegment portal = this->calcBorder(a, b);
	left = portal.from();
	right = portal.to();
	if (Vec3::dot(a.plane().normal(), Vec3::cross(right - a.barycenter(), left - a.barycenter())) < 0.0f)
		std::swap(left, right);
}
void NavMesh::connectTriangles()
{
	for (int i = 0; i < _tris.size(); ++i)
		for (int j = i + 1; j < _tris.size(); ++j)
			if (Triangle::isConnected(_tris[i], _tris[j]))
			{
				_tris[i].addAdjecnt(j);
				_tris[j].addAdjecnt(i);
			}
}
#pragma endregion