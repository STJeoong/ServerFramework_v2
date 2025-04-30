#pragma once
#include <vector>
#include "TJFMath.h"

class Component;
class Object
{
public:
	template<typename T, typename... Args>
	T* addComponent(Args&&... args);
	template<typename T>
	T* getComponent();
	void removeComponent(Component* component);

	void update(int dt);
	bool active() const { return _active; }
	void active(bool flag);
private:

	std::vector<Component*> _components;
	Vec3 _position;
	int _id = 0;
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