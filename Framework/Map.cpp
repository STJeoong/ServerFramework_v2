#include "pch.h"
#include "Map.h"
#include "Object.h"


#pragma region public
Map::Map(const std::string& fileName) : _nav(fileName) {}
Map::~Map() {}
void Map::add(const std::shared_ptr<Object>& obj)
{
	_objs.push_back(obj);
}
void Map::remove(const std::shared_ptr<Object>& obj)
{
	auto it = std::find(_objs.begin(), _objs.end(), obj);
	if (it == _objs.end())
		throw std::runtime_error("you try to remove non-existent object from map");
	_objs.erase(it);
}
void Map::update(float dt)
{
	for (auto& obj : _objs)
		if (obj->active())
			obj->update(dt);
}
#pragma endregion