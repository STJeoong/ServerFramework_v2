#include "pch.h"
#include "Object.h"
#include "Component.h"
#include "Map.h"
#include "AABBCollider.h"


#pragma region public
Object::~Object()
{
	for (Component* comp : _components)
		delete comp;
	for (AABBCollider* collider : _colliders)
		delete collider;
}
void Object::removeComponent(Component* component)
{
	auto it = std::find(_components.begin(), _components.end(), component);
	if (it == _components.end())
		return;
	delete (*it);
	_components.erase(it);
}
AABBCollider* Object::addCollider(const AABBDefine& def)
{
	AABBCollider* collider = new AABBCollider(this, def);
	_colliders.push_back(collider);
	if (_map != nullptr)
		_map->add(collider);
	return collider;
}
void Object::removeCollider(AABBCollider* collider)
{
	auto it = std::find(_colliders.begin(), _colliders.end(), collider);
	if (it == _colliders.end())
		throw std::runtime_error("you try to remove non-existent collider");
	if (_map != nullptr)
		_map->remove(collider);
	_colliders.erase(it);
	delete collider;
}
void Object::update(float dt)
{
	while (!_coroutines.empty())
	{
		_coroutines.front().resume();
		_coroutines.pop();
	}
	for (Component* comp : _components)
		if (comp->enabled())
			comp->update(dt);

	if (_oldPos == _pos)
		return;
	for (auto& collider : _colliders)
	{
		collider->updateAABB();
		_map->move(collider);
	}
	_oldPos = _pos;
}
void Object::onTriggerEnter(AABBCollider* my, AABBCollider* other)
{
	my->addOverlapped(other);
	for (Component* comp : _components)
		if (comp->enabled())
			comp->onTriggerEnter(my, other);
}
void Object::onTriggerStay(AABBCollider* my, AABBCollider* other)
{
	for (Component* comp : _components)
		if (comp->enabled())
			comp->onTriggerStay(my, other);
}
void Object::onTriggerExit(AABBCollider* my, AABBCollider* other)
{
	my->removeOverlapped(other);
	for (Component* comp : _components)
		if (comp->enabled())
			comp->onTriggerExit(my, other);
}
void Object::active(bool flag)
{
	if (_active == flag)
		return;
	_active = flag;
	for (Component* comp : _components)
	{
		if (!comp->enabled())
			continue;
		if (_active)
		{
			if (_map != nullptr)
				for (AABBCollider* collider : _colliders)
					_map->add(collider);
			comp->onEnable();
		}
		else
		{
			if (_map != nullptr)
				for (AABBCollider* collider : _colliders)
					_map->remove(collider);
			comp->onDisable();
		}
	}
}
bool Object::operator==(const Object& other)
{
	return _id == other._id;
}
void Object::push(std::coroutine_handle<CoPolicy> h)
{
	_coroutines.push(h);
}
#pragma endregion

#pragma region private
#pragma endregion