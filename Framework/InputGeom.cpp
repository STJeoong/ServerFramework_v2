#include "InputGeom.h"
#include <fstream>
#include <sstream>
#include "Vec3.h"

#pragma region public
void InputGeom::load(const std::string& fileName)
{
	std::ifstream fstream(fileName);
    
    std::string line;
    while (std::getline(fstream, line))
    {
        std::istringstream iss(line);
        std::string type;
        iss >> type;

        if (type == "v")
        {
            Point3 vertex;
            iss >> vertex.x >> vertex.y >> vertex.z;
            _vertices.push_back(vertex);
        }
        else if (type == "f")
        {
            int a, b, c;
            iss >> a >> b >> c;
            Triangle tri(_vertices[a - 1], _vertices[b - 1], _vertices[c - 1]);
            _tris.push_back(tri);
        }
    }

    _bMin = _bMax = _vertices[0];
    for (const Point3& vertex : _vertices)
    {
        _bMin.x = std::min(_bMin.x, vertex.x);
        _bMin.y = std::min(_bMin.y, vertex.y);
        _bMin.z = std::min(_bMin.z, vertex.z);
        _bMax.x = std::max(_bMax.x, vertex.x);
        _bMax.y = std::max(_bMax.y, vertex.y);
        _bMax.z = std::max(_bMax.z, vertex.z);
    }
}
#pragma endregion