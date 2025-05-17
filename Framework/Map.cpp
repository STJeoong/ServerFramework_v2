#include "pch.h"
#include "Map.h"
#include "Object.h"
#include "LayerFilter.h"

#pragma region public
Map::Map(const std::string& fileName) : _nav(fileName) {}
Map::~Map() {}
void Map::add(const std::shared_ptr<Object>& obj)
{
	for (AABBCollider* collider : obj->_colliders)
		this->add(collider);
	_objs.push_back(obj);
	obj->_map = this;
}
void Map::add(AABBCollider* collider)
{
	BVHNode* node = _bvh.insert(collider);
	collider->_node = node;
	_queryNodes.push_back(node);
}
void Map::remove(const std::shared_ptr<Object>& obj)
{
	auto it = std::find(_objs.begin(), _objs.end(), obj);
	if (it == _objs.end())
		throw std::runtime_error("you try to remove non-existent object from map");
	for (AABBCollider* collider : obj->_colliders)
		this->remove(collider);
	_objs.erase(it);
	obj->_map = nullptr;
}
void Map::remove(AABBCollider* collider)
{
	auto it = std::find(_queryNodes.begin(), _queryNodes.end(), collider->node());
	if (it != _queryNodes.end())
		_queryNodes.erase(it);
	_bvh.remove(collider->node());
	collider->_node = nullptr;

	// invoke exit event
	for (auto it = _oldPairs.begin(); it != _oldPairs.end();)
	{
		it = std::find_if(_oldPairs.begin(), _oldPairs.end(),
			[collider](auto& p) { return p.first->collider() == collider || p.second->collider() == collider; });
		if (it == _oldPairs.end())
			break;
		AABBCollider* colliderA = (*it).first->collider();
		AABBCollider* colliderB = (*it).second->collider();
		Object& objA = colliderA->attachedObj();
		Object& objB = colliderB->attachedObj();
		objA.onTriggerExit(colliderA, colliderB);
		objB.onTriggerExit(colliderB, colliderA);
		it = _oldPairs.erase(it);
	}
	// delete related pairs from newPairs
	if (_newPairs.empty())
		return;
	_newPairs.erase(std::remove_if(_newPairs.begin(), _newPairs.end(),
		[collider](auto& p) { return p.first->collider() == collider || p.second->collider() == collider; }), _newPairs.end());
}
void Map::move(AABBCollider* collider)
{
	_bvh.move(collider->node());
	auto it = std::find(_queryNodes.begin(), _queryNodes.end(), collider->node());
	if (it == _queryNodes.end())
		_queryNodes.push_back(collider->node());
}
void Map::update(float dt)
{
	// TODO : update에서 obj 삭제하면 안됨. (예약받아서 삭제하든가 해야됨)
	for (auto& obj : _objs)
		if (obj->active())
			obj->update(dt);

	_newPairs.clear();
	_bvh.makePairs(_queryNodes, _newPairs);
	_queryNodes.clear();
	this->pruneOldPairs();
	this->importNewPairs();
}
#pragma endregion





#pragma region private
void Map::pruneOldPairs()
{
	for (auto it = _oldPairs.begin(); it != _oldPairs.end();)
	{
		AABBCollider* colliderA = (*it).first->collider();
		AABBCollider* colliderB = (*it).second->collider();
		Object& objA = colliderA->attachedObj();
		Object& objB = colliderB->attachedObj();
		if (!LayerFilter::detectable(colliderA->layer(), colliderB->layer()) ||	!colliderA->aabb().overlaps(colliderB->aabb()))
		{
			objA.onTriggerExit(colliderA, colliderB);
			objB.onTriggerExit(colliderB, colliderA);
			it = _oldPairs.erase(it);
		}
		else
			++it;
	}

	for (auto& p : _oldPairs)
	{
		AABBCollider* colliderA = p.first->collider();
		AABBCollider* colliderB = p.second->collider();
		Object& objA = colliderA->attachedObj();
		Object& objB = colliderB->attachedObj();
		objA.onTriggerStay(colliderA, colliderB);
		objB.onTriggerStay(colliderB, colliderA);
	}
}
void Map::importNewPairs()
{
	for (auto& p : _newPairs)
	{
		AABBCollider* colliderA = p.first->collider();
		AABBCollider* colliderB = p.second->collider();
		Object& objA = colliderA->attachedObj();
		Object& objB = colliderB->attachedObj();
		auto& overlappedA = colliderA->overlapped();
		auto it = std::find(overlappedA.begin(), overlappedA.end(), colliderB);
		if (it != overlappedA.end())
			continue;
		objA.onTriggerEnter(colliderA, colliderB);
		objB.onTriggerEnter(colliderB, colliderA);
		_oldPairs.push_back(p);
	}
}
#pragma endregion
