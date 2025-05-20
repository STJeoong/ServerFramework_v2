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

	_isObjRemoved = true;
	for (AABBCollider* collider : obj->_colliders)
		this->remove(collider);
	obj->_map = nullptr;
	it->reset();
}
void Map::remove(AABBCollider* collider)
{
	auto it = std::find(_queryNodes.begin(), _queryNodes.end(), collider->node());
	if (it != _queryNodes.end())
		_queryNodes.erase(it);
	_bvh.remove(collider->node());
	collider->_node = nullptr;

	// invoke exit event
	for (auto it = _oldPairs.begin(); it != _oldPairs.end(); ++it)
	{
		it = std::find_if(it, _oldPairs.end(),
			[collider](auto& p)
			{ return (p.first != nullptr && p.second != nullptr) && (p.first->collider() == collider || p.second->collider() == collider); });
		if (it == _oldPairs.end())
			break;
		_isOldPairRemoved = true;
		AABBCollider* colliderA = (*it).first->collider();
		AABBCollider* colliderB = (*it).second->collider();
		Object& objA = colliderA->attachedObj();
		Object& objB = colliderB->attachedObj();
		(*it).first = (*it).second = nullptr;
		objA.onTriggerExit(colliderA, colliderB);
		objB.onTriggerExit(colliderB, colliderA);
	}
	// delete related pairs from newPairs
	if (_newPairs.empty())
		return;
	for (auto it = _newPairs.begin(); it != _newPairs.end(); ++it)
	{
		it = std::find_if(it, _newPairs.end(),
			[collider](auto& p)
			{ return (p.first != nullptr && p.second != nullptr) && (p.first->collider() == collider || p.second->collider() == collider); });
		if (it == _newPairs.end())
			break;
		(*it).first = (*it).second = nullptr;
	}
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
	for (auto& obj : _objs)
		if (obj != nullptr && obj->active())
			obj->update(dt);

	_newPairs.clear();
	_bvh.makePairs(_queryNodes, _newPairs);
	_queryNodes.clear();
	this->pruneOldPairs();
	this->importNewPairs();

	if (_isObjRemoved)
		_objs.erase(std::remove(_objs.begin(), _objs.end(), nullptr), _objs.end());
	if (_isOldPairRemoved)
		_oldPairs.erase(std::remove(_oldPairs.begin(), _oldPairs.end(), std::pair<BVHNode*, BVHNode*>(nullptr,nullptr)), _oldPairs.end());
	_isObjRemoved = _isOldPairRemoved = false;
}
#pragma endregion





#pragma region private
void Map::pruneOldPairs()
{
	for (auto& p : _oldPairs)
	{
		if (p.first == nullptr || p.second == nullptr)
			continue;
		AABBCollider* colliderA = p.first->collider();
		AABBCollider* colliderB = p.second->collider();
		Object& objA = colliderA->attachedObj();
		Object& objB = colliderB->attachedObj();
		if (LayerFilter::detectable(colliderA->layer(), colliderB->layer()) && colliderA->aabb().overlaps(colliderB->aabb()))
			continue;
		_isOldPairRemoved = true;
		p.first = p.second = nullptr;
		objA.onTriggerExit(colliderA, colliderB);
		objB.onTriggerExit(colliderB, colliderA);
	}

	for (auto& p : _oldPairs)
	{
		if (p.first == nullptr || p.second == nullptr)
			continue;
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
		if (p.first == nullptr || p.second == nullptr)
			continue;
		AABBCollider* colliderA = p.first->collider();
		AABBCollider* colliderB = p.second->collider();
		Object& objA = colliderA->attachedObj();
		Object& objB = colliderB->attachedObj();
		auto& overlappedA = colliderA->overlapped();
		auto it = std::find(overlappedA.begin(), overlappedA.end(), colliderB);
		if (it != overlappedA.end())
			continue;
		_oldPairs.push_back(p);
		objA.onTriggerEnter(colliderA, colliderB);
		objB.onTriggerEnter(colliderB, colliderA);
	}
}
#pragma endregion
