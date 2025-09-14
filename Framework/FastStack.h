#pragma once
#include <stdexcept>
template<typename T>
class FastStack
{
public:
	FastStack(int capacity = 1000);
	~FastStack();
	FastStack(const FastStack& other);
	FastStack(FastStack&& other) noexcept;
	FastStack& operator=(const FastStack& other);
	FastStack& operator=(FastStack&& other) noexcept;
	void push(T&& val);
	void push(const T& val);
	void pop();
	void clear();
	void reserve(int newCapacity);
	const T& top() const;
	bool empty() const;
	int size() const;
private:
	T* _arr = nullptr;
	int _capacity = 0;
	int _last = -1;
};

template<typename T>
inline FastStack<T>::FastStack(int capacity) : _capacity(capacity)
{
	_arr = new T[capacity];
}
template<typename T>
inline FastStack<T>::~FastStack()
{
	delete[] _arr;
}
template<typename T>
inline FastStack<T>::FastStack(const FastStack<T>& other) : _capacity(other._capacity), _last(other._last)
{
	_arr = new T[_capacity];
	for (int i = 0; i <= _last; ++i)
		_arr[i] = other._arr[i];
}
template<typename T>
inline FastStack<T>::FastStack(FastStack<T>&& other) noexcept : _arr(other._arr), _capacity(other._capacity), _last(other._last)
{
	other._arr = nullptr;
	other._capacity = 0;
	other._last = -1;
}
template<typename T>
inline FastStack<T>& FastStack<T>::operator=(const FastStack<T>& other)
{
	delete[] _arr;
	_capacity = other._capacity;
	_last = other._last;
	_arr = new T[_capacity];
	for (int i = 0; i <= _last; ++i)
		_arr[i] = other._arr[i];
	return *this;
}
template<typename T>
inline FastStack<T>& FastStack<T>::operator=(FastStack<T>&& other) noexcept
{
	delete[] _arr;
	_capacity = other._capacity;
	_last = other._last;
	_arr = other._arr;
	other._arr = nullptr;
	other._capacity = 0;
	other._last = -1;
	return *this;
}
template<typename T>
inline void FastStack<T>::push(T&& val)
{
	if (_last == _capacity - 1)
		this->reserve(_capacity * 2);
	_arr[++_last] = std::move(val);
}
template<typename T>
inline void FastStack<T>::push(const T& val)
{
	if (_last == _capacity - 1)
		this->reserve(_capacity * 2);
	_arr[++_last] = val;
}
template<typename T>
inline void FastStack<T>::pop()
{
	if (this->empty())
		throw std::runtime_error("pop() when FastStack is empty");
	--_last;
}
template<typename T>
inline void FastStack<T>::clear()
{
	_last = -1;
}
template<typename T>
inline void FastStack<T>::reserve(int newCapacity)
{
	T* temp = _arr;
	_arr = new T[newCapacity];
	for (int i = 0; i <= _last && i < newCapacity; ++i)
		_arr[i] = std::move(temp[i]);
	_capacity = newCapacity;
	if (_last >= newCapacity)
		_last = newCapacity - 1;
	delete[] temp;
}
template<typename T>
inline const T& FastStack<T>::top() const
{
	if (this->empty())
		throw std::runtime_error("top() when FastStack is empty");
	return _arr[_last];
}
template<typename T>
inline bool FastStack<T>::empty() const
{
	return _last == -1;
}
template<typename T>
inline int FastStack<T>::size() const
{
	return _last + 1;
}