#pragma once
#include <vector>
#include "TJFMath.h"

class Map;
class Component;
class Object
{
public:
	Object(int id) : _id(id) {}
	virtual ~Object() = default;
	template<typename T, typename... Args>
	T* addComponent(Args&&... args);
	template<typename T>
	T* getComponent();
	void removeComponent(Component* component);

	virtual void update(float dt);
	bool active() const { return _active; }
	void active(bool flag);
	int id() const { return _id; }
protected:
	Map* _map = nullptr;
	Vec3 _position = { 0.0f,0.0f,0.0f };
	Vec3 _forward = Vec3::Z;
	const int _id = 0;
private:
	std::vector<Component*> _components;
	bool _active = true;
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