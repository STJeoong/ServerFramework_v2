#pragma once
#include <vector>

class DynamicMapTree;
class Object;
class Map
{
public:
	void update(int dt);
private:
	std::vector<Object*> _objs;
	DynamicMapTree* _dynamicTree = nullptr;
};