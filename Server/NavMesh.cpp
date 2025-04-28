#include "NavMesh.h"
#include <fstream>
#include <format>
#include <span>
#include "Structs.h"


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
	MinHeap<std::tuple<float, float, int>> pq;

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
	this->straighten(pathTri, start, end, path);
	this->compress(path, pathTri);
	return true;
}
#pragma endregion



#pragma region private
void NavMesh::straighten(const std::vector<int>& pathTri, const Vec3& start, const Vec3& end, std::vector<Vec3>& path)
{
	int idx = 0; // 현재 waypoint가 있는 삼각형 인덱스
	int size = pathTri.size();
	path.push_back(start);
	Vec3 current = start;
	while (true)
	{
		LineSegment line(current, end);
		bool outOfPath = false;
		for (int j = idx; j < size - 1; ++j)
		{
			const Triangle& ta = _tris[pathTri[j]];
			const Triangle& tb = _tris[pathTri[j + 1]];
			LineSegment border = this->calcBorder(ta, tb);
			if (LineSegment::isParallel(line, border))
			{
				current = border.supportPoint(line.dir());
				outOfPath = true;
			}
			else
			{
				const Plane& pa = ta.plane();
				const Plane& pb = tb.plane();
				LineSegment projectedLine = line;
				if (!pa.isOnPlane(line) && !pb.isOnPlane(line))
					projectedLine = pa.project(line);
				if (!LineSegment::isIntersect(projectedLine, border))
				{
					current = border.closestPoint(projectedLine);
					outOfPath = true;
				}
			}
			if (!outOfPath)
				continue;
			size_t cnt = j - idx + 2;
			this->makeWayPoint(path, line, { pathTri.begin() + idx, cnt });
			idx = j + 1;
			break;
		}
		if (!outOfPath)
			break;
	}
	size_t cnt = size - idx;
	this->makeWayPoint(path, { current, end }, { pathTri.begin() + idx, cnt });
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