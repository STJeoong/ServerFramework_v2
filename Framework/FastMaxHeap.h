#pragma once
#include <stdexcept>

template<typename T>
class FastMaxHeap
{
public:
	FastMaxHeap(int capacity = 1000);
	~FastMaxHeap();
	FastMaxHeap(const FastMaxHeap& other);
	FastMaxHeap(FastMaxHeap&& other) noexcept;
	FastMaxHeap& operator=(const FastMaxHeap& other);
	FastMaxHeap& operator=(FastMaxHeap&& other) noexcept;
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
inline FastMaxHeap<T>::FastMaxHeap(int capacity) : _capacity(capacity)
{
	_arr = new T[capacity];
}
template<typename T>
inline FastMaxHeap<T>::~FastMaxHeap()
{
	delete[] _arr;
}
template<typename T>
inline FastMaxHeap<T>::FastMaxHeap(const FastMaxHeap<T>& other) : _capacity(other._capacity), _last(other._last)
{
	_arr = new T[_capacity];
	for (int i = 0; i <= _last; ++i)
		_arr[i] = other._arr[i];
}
template<typename T>
inline FastMaxHeap<T>::FastMaxHeap(FastMaxHeap<T>&& other) noexcept : _arr(other._arr), _capacity(other._capacity), _last(other._last)
{
	other._arr = nullptr;
	other._capacity = other._last = 0;
}
template<typename T>
inline FastMaxHeap<T>& FastMaxHeap<T>::operator=(const FastMaxHeap<T>& other)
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
inline FastMaxHeap<T>& FastMaxHeap<T>::operator=(FastMaxHeap<T>&& other) noexcept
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
inline void FastMaxHeap<T>::push(T&& val)
{
	if (_last == _capacity - 1)
		this->reserve(_capacity * 2);
	_arr[++_last] = std::move(val);
	int idx = _last;
	while (idx > 1)
	{
		const T& cur = _arr[idx];
		const T& parent = _arr[idx / 2];
		if (!(parent < cur))
			break;
		std::swap(_arr[idx], _arr[idx / 2]);
		idx /= 2;
	}
}
template<typename T>
inline void FastMaxHeap<T>::push(const T& val)
{
	if (_last == _capacity - 1)
		this->reserve(_capacity * 2);
	_arr[++_last] = val;
	int idx = _last;
	while (idx > 1)
	{
		const T& cur = _arr[idx];
		const T& parent = _arr[idx / 2];
		if (!(parent < cur))
			break;
		std::swap(_arr[idx], _arr[idx / 2]);
		idx /= 2;
	}
}
template<typename T>
inline void FastMaxHeap<T>::pop()
{
	if (this->empty())
		throw std::runtime_error("pop() when FastMaxHeap is empty");
	_arr[1] = _arr[_last--];
	int idx = 1;
	while (idx * 2 <= _last)
	{
		const T& cur = _arr[idx];
		const T& left = _arr[idx * 2];
		const T& right = _arr[idx * 2 + 1];
		if (idx * 2 == _last)
		{
			if (!(cur < left))
				break;
			std::swap(_arr[idx], _arr[idx * 2]);
			idx *= 2;
		}
		else
		{
			if (!(cur < left) && !(cur < right))
				break;
			if (left < right)
			{
				std::swap(_arr[idx], _arr[idx * 2 + 1]);
				idx = idx * 2 + 1;
			}
			else
			{
				std::swap(_arr[idx], _arr[idx * 2]);
				idx *= 2;
			}
		}
	}
}
template<typename T>
inline const T& FastMaxHeap<T>::top() const
{
	if (this->empty())
		throw std::runtime_error("top() when FastMaxHeap is empty");
	return _arr[1];
}
template<typename T>
inline void FastMaxHeap<T>::clear()
{
	_last = 0;
}
template<typename T>
inline void FastMaxHeap<T>::reserve(int newCapacity)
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
inline bool FastMaxHeap<T>::empty() const
{
	return _last == 0;
}
template<typename T>
inline int FastMaxHeap<T>::size() const
{
	return _last;
}