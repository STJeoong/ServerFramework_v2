#pragma once

template<typename T>
class ObjectPool
{
public:
	ObjectPool(void (*onGet)(T* obj) = nullptr, void (*onRelease)(T* obj) = nullptr, int capacity = 1000);
	ObjectPool(ObjectPool&& other) = delete;
	ObjectPool(const ObjectPool& other) = delete;
	ObjectPool& operator=(const ObjectPool& other) = delete;
	ObjectPool& operator=(ObjectPool&& other) = delete;
	~ObjectPool();
	T* get();
	void release(T* obj);
private:
	void reserve(int newCapacity);

	T** _arr = nullptr;
	int _capacity;
	int _last;
	void (*_onGet)(T* obj) = nullptr;
	void (*_onRelease)(T* obj) = nullptr;
};


template<typename T>
inline ObjectPool<T>::ObjectPool(void (*onGet)(T* obj), void (*onRelease)(T* obj), int capacity)
	: _onGet(onGet), _onRelease(onRelease), _capacity(capacity), _last(capacity - 1)
{
	_arr = new T * [capacity] {};
	for (int i = 0; i < capacity; ++i)
		_arr[i] = new T();
}
template<typename T>
inline ObjectPool<T>::~ObjectPool()
{
	for (int i = 0; i < _capacity; ++i)
		delete _arr[i];
	delete[] _arr;
}
template<typename T>
inline T* ObjectPool<T>::get()
{
	if (_last == -1)
		this->reserve(_capacity * 2);
	T* ret = _arr[_last];
	_arr[_last] = nullptr;
	--_last;
	if (_onGet != nullptr)
		_onGet(ret);
	return ret;
}
template<typename T>
inline void ObjectPool<T>::release(T* obj)
{
	if (_last == _capacity - 1)
	{
		delete obj;
		return;
	}
	if (_onRelease != nullptr)
		_onRelease(obj);
	_arr[++_last] = obj;
}
template<typename T>
inline void ObjectPool<T>::reserve(int newCapacity)
{
	T** temp = _arr;
	_arr = new T * [newCapacity] {};
	for (int i = 0; i < newCapacity - _capacity; ++i)
		_arr[i] = new T();
	_last = newCapacity - _capacity - 1;
	_capacity = newCapacity;
	delete[] temp;
}