#pragma once
#include <stdexcept>

/// <summary>
/// FastMinHeap vs std::priority_queue
/// worst case(오름차순으로 1000만개 push) : 11982ms vs 13595ms
/// best case(내림차순으로 1000만개 push) : 6745ms vs 11031ms
/// push 후 바로 pop 1000만번 : 125ms vs 6349ms
/// </summary>
/// <typeparam name="T"></typeparam>

template<typename T>
class FastMinHeap
{
public:
	FastMinHeap(int capacity = 1000);
	~FastMinHeap();
	FastMinHeap(const FastMinHeap& other);
	FastMinHeap(FastMinHeap&& other) noexcept;
	FastMinHeap& operator=(const FastMinHeap& other);
	FastMinHeap& operator=(FastMinHeap&& other) noexcept;
	void push(T&& val);
	void push(const T& val);
	void pop();
	const T& top() const;
	void clear();
	void reserve(int newCapacity);
	bool empty() const;
	int size() const;
private:
	T* _arr = nullptr;
	int _capacity = 0;
	int _last = 0;
};

template<typename T>
inline FastMinHeap<T>::FastMinHeap(int capacity) : _capacity(capacity)
{
	_arr = new T[capacity];
}
template<typename T>
inline FastMinHeap<T>::~FastMinHeap()
{
	delete[] _arr;
}
template<typename T>
inline FastMinHeap<T>::FastMinHeap(const FastMinHeap<T>& other) : _capacity(other._capacity), _last(other._last)
{
	_arr = new T[_capacity];
	for (int i = 0; i <= _last; ++i)
		_arr[i] = other._arr[i];
}
template<typename T>
inline FastMinHeap<T>::FastMinHeap(FastMinHeap<T>&& other) noexcept : _arr(other._arr), _capacity(other._capacity), _last(other._last)
{
	other._arr = nullptr;
	other._capacity = other._last = 0;
}
template<typename T>
inline FastMinHeap<T>& FastMinHeap<T>::operator=(const FastMinHeap<T>& other)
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
inline FastMinHeap<T>& FastMinHeap<T>::operator=(FastMinHeap<T>&& other) noexcept
{
	delete[] _arr;
	_capacity = other._capacity;
	_last = other._last;
	_arr = other._arr;
	other._arr = nullptr;
	other._capacity = other._last = 0;
	return *this;
}
template<typename T>
inline void FastMinHeap<T>::push(T&& val)
{
	if (_last == _capacity - 1)
		this->reserve(_capacity * 2);
	_arr[++_last] = std::move(val);
	int idx = _last;
	while (idx > 1)
	{
		const T& cur = _arr[idx];
		const T& parent = _arr[idx / 2];
		if (!(cur < parent))
			break;
		std::swap(_arr[idx], _arr[idx / 2]);
		idx /= 2;
	}
}
template<typename T>
inline void FastMinHeap<T>::push(const T& val)
{
	if (_last == _capacity - 1)
		this->reserve(_capacity * 2);
	_arr[++_last] = val;
	int idx = _last;
	while (idx > 1)
	{
		const T& cur = _arr[idx];
		const T& parent = _arr[idx / 2];
		if (!(cur < parent))
			break;
		std::swap(_arr[idx], _arr[idx / 2]);
		idx /= 2;
	}
}
template<typename T>
inline void FastMinHeap<T>::pop()
{
	if (this->empty())
		throw std::runtime_error("pop() when FastMinHeap is empty");
	_arr[1] = _arr[_last--];
	int idx = 1;
	while (idx * 2 <= _last)
	{
		const T& cur = _arr[idx];
		const T& left = _arr[idx * 2];
		const T& right = _arr[idx * 2 + 1];
		if (idx * 2 == _last)
		{
			if (!(left < cur))
				break;
			std::swap(_arr[idx], _arr[idx * 2]);
			idx *= 2;
		}
		else
		{
			if (!(left < cur) && !(right < cur))
				break;
			if (left < right)
			{
				std::swap(_arr[idx], _arr[idx * 2]);
				idx *= 2;
			}
			else
			{
				std::swap(_arr[idx], _arr[idx * 2 + 1]);
				idx = idx * 2 + 1;
			}
		}
	}
}
template<typename T>
inline const T& FastMinHeap<T>::top() const
{
	if (this->empty())
		throw std::runtime_error("top() when FastMinHeap is empty");
	return _arr[1];
}
template<typename T>
inline void FastMinHeap<T>::clear()
{
	_last = 0;
}
template<typename T>
inline void FastMinHeap<T>::reserve(int newCapacity)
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
inline bool FastMinHeap<T>::empty() const
{
	return _last == 0;
}
template<typename T>
inline int FastMinHeap<T>::size() const
{
	return _last;
}