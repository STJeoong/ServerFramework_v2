#pragma once

//TODO
template<typename T>
class FastQueue
{
public:
	FastQueue(int capacity = 1000);
	~FastQueue();
	void push(T&& val);
	void push(const T& val);
	void pop();
	void clear();
	void reserve(int newCapacity);
	const T& front() const;
	bool empty() const;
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
			_arr[i - _popIdx] = temp[i - _capacity];
		else
			_arr[i - _popIdx] = temp[i];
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