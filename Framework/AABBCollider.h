#pragma once
#include <vector>
#include "TJFCollisionStructs.h"
#include "AABB.h"
class BVHNode;
class Object;
class Map;
class AABBCollider
{
	friend class Map;
public:
	AABBCollider(Object* obj, const AABBDefine& def);
	int layer() const { return _def.layer; }
	void layer(int newLayer) { _def.layer = newLayer; }
	Object& attachedObj() const { return _attachedObj; }
	const AABB& aabb() const { return _aabb; }
	void updateAABB();
	BVHNode* node() const { return _node; }
	const std::vector<AABBCollider*> overlapped() const { return _overlapped; }
	void addOverlapped(AABBCollider* collider);
	void removeOverlapped(AABBCollider* collider);
private:
	Object& _attachedObj;
	AABBDefine _def;
	BVHNode* _node = nullptr;
	AABB _aabb;
	std::vector<AABBCollider*> _overlapped;
};