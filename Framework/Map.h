#pragma once
#include <string>
#include <memory>
#include <vector>
#include "NavMesh.h"

class Object;
class Map
{
public:
	Map(const std::string& fileName);
	~Map();
	void add(const std::shared_ptr<Object>& obj);
	void remove(const std::shared_ptr<Object>& obj);
	void update(float dt);
	const NavMesh& nav() const { return _nav; }
private:


	std::vector<std::shared_ptr<Object>> _objs;
	NavMesh _nav;
};