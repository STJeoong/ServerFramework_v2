#pragma once
#include <stdexcept>
/// <summary>
/// FastQueue vs std::queue
/// 1000만개 넣었다가 1000만개 pop => 278ms vs 3622ms
/// 한개씩 push, pop 1000만번 => 160ms vs 3417ms
/// </summary>
/// <typeparam name="T"></typeparam>
template<typename T>
class FastQueue
{
public:
	FastQueue(int capacity = 1000);
	~FastQueue();
	FastQueue(const FastQueue& other);
	FastQueue(FastQueue&& other) noexcept;
	FastQueue& operator=(const FastQueue& other);
	FastQueue& operator=(FastQueue&& other) noexcept;
	void push(T&& val);
	void push(const T& val);
	void pop();
	void clear();
	void reserve(int newCapacity);
	const T& front() const;
	bool empty() const;
	int size() const;
private:
	T* _arr = nullptr;
	int _capacity = 0;
	int _size = 0;
	int _pushIdx = 0;
	int _popIdx = 0;
};

template<typename T>
inline FastQueue<T>::FastQueue(int capacity) : _capacity(capacity)
{
	_arr = new T[capacity];
}
template<typename T>
inline FastQueue<T>::~FastQueue()
{
	delete[] _arr;
}
template<typename T>
inline FastQueue<T>::FastQueue(const FastQueue<T>& other) 
	: _capacity(other._capacity), _size(other._size), _pushIdx(other._pushIdx), _popIdx(other._popIdx)
{
	_arr = new T[_capacity];
	for (int i = _popIdx; i < _popIdx + _size; ++i)
	{
		if (i >= _capacity)
			_arr[i - _capacity] = other._arr[i - _capacity];
		else
			_arr[i] = other._arr[i];
	}
}
template<typename T>
inline FastQueue<T>::FastQueue(FastQueue<T>&& other) noexcept
	: _arr(other._arr), _capacity(other._capacity), _size(other._size), _pushIdx(other._pushIdx), _popIdx(other._popIdx)
{
	other._arr = nullptr;
	other._capacity = other._size = other._pushIdx = other._popIdx = 0;
}
template<typename T>
inline FastQueue<T>& FastQueue<T>::operator=(const FastQueue<T>& other)
{
	delete[] _arr;
	_capacity = other._capacity;
	_size = other._size;
	_pushIdx = other._pushIdx;
	_popIdx = other._popIdx;
	_arr = new T[_capacity];
	for (int i = _popIdx; i < _popIdx + _size; ++i)
	{
		if (i >= _capacity)
			_arr[i - _capacity] = other._arr[i - _capacity];
		else
			_arr[i] = other._arr[i];
	}
	return *this;
}
template<typename T>
inline FastQueue<T>& FastQueue<T>::operator=(FastQueue<T>&& other) noexcept
{
	delete[] _arr;
	_capacity = other._capacity;
	_size = other._size;
	_pushIdx = other._pushIdx;
	_popIdx = other._popIdx;
	_arr = other._arr;
	other._arr = nullptr;
	other._capacity = other._size = other._pushIdx = other._popIdx = 0;
	return *this;
}
template<typename T>
inline void FastQueue<T>::push(T&& val)
{
	if (_size == _capacity)
		this->reserve(_capacity * 2);
	++_size;
	_arr[_pushIdx] = std::move(val);
	_pushIdx = _pushIdx == (_capacity - 1) ? 0 : (_pushIdx + 1);
}
template<typename T>
inline void FastQueue<T>::push(const T& val)
{
	if (_size == _capacity)
		this->reserve(_capacity * 2);
	++_size;
	_arr[_pushIdx] = val;
	_pushIdx = _pushIdx == (_capacity - 1) ? 0 : (_pushIdx + 1);
}
template<typename T>
inline void FastQueue<T>::pop()
{
	if (this->empty())
		throw std::runtime_error("pop() when FastQueue is empty");
	--_size;
	_popIdx = _popIdx == (_capacity - 1) ? 0 : (_popIdx + 1);
}
template<typename T>
inline void FastQueue<T>::clear()
{
	_popIdx = _pushIdx = _size = 0;
}
template<typename T>
inline void FastQueue<T>::reserve(int newCapacity)
{
	T* temp = _arr;
	_arr = new T[newCapacity];
	for (int i = _popIdx; i < _popIdx + _size && i < _popIdx + newCapacity; ++i)
	{
		if (i >= _capacity)
			_arr[i - _popIdx] = std::move(temp[i - _capacity]);
		else
			_arr[i - _popIdx] = std::move(temp[i]);
	}
	_capacity = newCapacity;
	_popIdx = 0;
	if (_size > newCapacity)
		_size = newCapacity;
	_pushIdx = _size;
	delete[] temp;
}
template<typename T>
inline const T& FastQueue<T>::front() const
{
	if (this->empty())
		throw std::runtime_error("front() when FastQueue is empty");
	return _arr[_popIdx];
}
template<typename T>
inline bool FastQueue<T>::empty() const
{
	return _size == 0;
}
template<typename T>
inline int FastQueue<T>::size() const
{
	return _size;
}