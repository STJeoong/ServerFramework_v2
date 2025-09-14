#pragma once
#include <vector>
#include <memory>
#include "TJFMath.h"
#include "TJFUtils.h"
#include "TJFCollisionStructs.h"
#include "TJFCoroutine.h"

class Map;
class Component;
class AABBCollider;
class Object : public ITaskProcessible
{
	friend class Map;
public:
	Object(int id) : _id(id) {}
	virtual ~Object();
	template<typename T, typename... Args>
	T* addComponent(Args&&... args);
	template<typename T>
	T* getComponent();
	void removeComponent(Component* component);
	AABBCollider* addCollider(const AABBDefine& def);
	void removeCollider(AABBCollider* collider);

	int triIdx() const { return _triIdx; }
	const Vec3& pos() const { return _pos; }
	const Vec3& dest() const { return _dest; }
	const Vec3& forward() const { return _forward; }
	Map* map() const { return _map; }
	bool active() const { return _active; }
	void active(bool flag);
	int id() const { return _id; }
	void me(const std::shared_ptr<Object>& s) { if (s.get() == this) _me = s; }
	bool operator==(const Object& other);

	// ITaskProcessible을(를) 통해 상속됨
	virtual void push(std::coroutine_handle<CoPolicy> h) override;
protected:
	virtual void update(float dt);
	virtual void onTriggerEnter(AABBCollider* my, AABBCollider* other);
	virtual void onTriggerStay(AABBCollider* my, AABBCollider* other);
	virtual void onTriggerExit(AABBCollider* my, AABBCollider* other);

	std::weak_ptr<Object> _me;
	const int _id = 0;
	int _triIdx = 0;
	Vec3 _pos = { 0.0f,0.0f,0.0f };
	Vec3 _dest = {};
	Vec3 _forward = Vec3::Z;
	Map* _map = nullptr;
private:
	FastQueue<std::coroutine_handle<CoPolicy>> _coroutines;
	std::vector<Component*> _components;
	std::vector<AABBCollider*> _colliders;
	bool _active = true;
	Vec3 _oldPos = {};
};

template<typename T, typename ...Args>
inline T* Object::addComponent(Args&& ...args)
{
	T* ret = new T(this, std::forward<Args>(args)...);
	_components.push_back(ret);
	return ret;
}
template<typename T>
inline T* Object::getComponent()
{
	T* ret = nullptr;
	for (Component* comp : _components)
		if ((ret = dynamic_cast<T*>(comp)) != nullptr)
			return ret;
	return nullptr;
}