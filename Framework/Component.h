#pragma once

class AABBCollider;
class Object;
class Component
{
	friend class Object;
public:
	Component(Object* obj) : _obj(*obj) {}
	virtual ~Component() = default;
	bool enabled() const { return _enabled; }
	void enabled(bool flag);
protected:
	virtual void update(float dt) {}
	virtual void onEnable() {}
	virtual void onDisable() {}
	virtual void onTriggerEnter(AABBCollider* my, AABBCollider* other) {}
	virtual void onTriggerStay(AABBCollider* my, AABBCollider* other) {}
	virtual void onTriggerExit(AABBCollider* my, AABBCollider* other) {}


	Object& _obj;
private:
	bool _enabled = true;
};