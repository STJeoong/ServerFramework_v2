#include "pch.h"
#include "AABBCollider.h"
#include "TJFMath.h"
#include "Object.h"
#include "Map.h"

AABBCollider::AABBCollider(Object* obj, const AABBDefine& def) : _attachedObj(*obj), _def(def)
{
	if (_def.halfSize.x < EPSILON)
		_def.halfSize.x = EPSILON;
	if (_def.halfSize.y < EPSILON)
		_def.halfSize.y = EPSILON;
	if (_def.halfSize.z < EPSILON)
		_def.halfSize.z = EPSILON;
	this->updateAABB();
}
void AABBCollider::updateAABB()
{
	Vec3 center = _attachedObj.pos() + _def.offset;
	_aabb = { center - _def.halfSize, center + _def.halfSize };
}
void AABBCollider::addOverlapped(AABBCollider* collider)
{
	_overlapped.push_back(collider);
}
void AABBCollider::removeOverlapped(AABBCollider* collider)
{
	auto it = std::find(_overlapped.begin(), _overlapped.end(), collider);
	if (it == _overlapped.end())
		throw std::runtime_error("you try to remove non-overlapped collider");
	_overlapped.erase(it);
}