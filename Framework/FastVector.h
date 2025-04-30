#pragma once
template<typename T>
class FastVector
{
public:
	FastVector(int cnt, const T& val, int capacity = 1000);
	FastVector(int cnt, T&& val, int capacity = 1000);
	FastVector(int capacity = 1000);
	~FastVector();
	void push_back(T&& val);
	void push_back(const T& val);
	void insert(int at, T&& val);
	void insert(int at, const T& val);
	void erase(int at);
	int size() const;
	void clear();
	void resize(int newSize, const T& val);
	void resize(int newSize, T&& val);
	void reserve(int newCapacity);
	T& operator[](int idx);
	T* raw() { return _arr; }
	const T& operator[](int idx) const;
	const T* raw() const { return _arr; }
private:
	T* _arr = nullptr;
	int _capacity = 0;
	int _size = 0;
};

template<typename T>
inline FastVector<T>::FastVector(int cnt, const T& val, int capacity)
{
	if (cnt > capacity)
		capacity = cnt;
	_arr = new T[capacity];
	_capacity = capacity;
	_size = cnt;
	for (int i = 0; i < cnt; ++i)
		_arr[i] = val;
}
template<typename T>
inline FastVector<T>::FastVector(int cnt, T&& val, int capacity)
{
	if (cnt > capacity)
		capacity = cnt;
	_arr = new T[capacity];
	_capacity = capacity;
	_size = cnt;
	for (int i = 0; i < cnt; ++i)
		_arr[i] = val;
}
template<typename T>
inline FastVector<T>::FastVector(int capacity) : _capacity(capacity)
{
	_arr = new T[capacity];
}
template<typename T>
inline FastVector<T>::~FastVector()
{
	delete[] _arr;
}
template<typename T>
inline void FastVector<T>::push_back(T&& val)
{
	if (_size == _capacity)
		this->reserve(_capacity * 2);
	_arr[_size++] = std::move(val);
}
template<typename T>
inline void FastVector<T>::push_back(const T& val)
{
	if (_size == _capacity)
		this->reserve(_capacity * 2);
	_arr[_size++] = std::move(val);
}
template<typename T>
inline void FastVector<T>::insert(int at, T&& val)
{
	if (at > _size)
		throw std::runtime_error("insert() out of range FastVector");
	if (_size == _capacity)
		this->reserve(_capacity * 2);
	for (int i = _size - 1; i >= at; --i)
		_arr[i + 1] = std::move(_arr[i]);
	_arr[at] = std::move(val);
}
template<typename T>
inline void FastVector<T>::insert(int at, const T& val)
{
	if (at > _size)
		throw std::runtime_error("insert() out of range FastVector");
	if (_size == _capacity)
		this->reserve(_capacity * 2);
	for (int i = _size - 1; i >= at; --i)
		_arr[i + 1] = std::move(_arr[i]);
	_arr[at] = val;
	++_size;
}
template<typename T>
inline void FastVector<T>::erase(int at)
{
	if (at >= _size)
		throw std::runtime_error("erase() out of range FastVector");
	for (int i = at; i < _size - 1; ++i)
		_arr[i] = std::move(_arr[i + 1]);
	--_size;
}
template<typename T>
inline int FastVector<T>::size() const
{
	return _size;
}
template<typename T>
inline void FastVector<T>::clear()
{
	_size = 0;
}
template<typename T>
inline void FastVector<T>::resize(int newSize, const T& val)
{
	if (newSize > _capacity)
		this->reserve(newSize);
	for (int i = _size; i < newSize; ++i)
		_arr[i] = val;
	_size = newSize;
}
template<typename T>
inline void FastVector<T>::resize(int newSize, T&& val)
{
	if (newSize > _capacity)
		this->reserve(newSize);
	for (int i = _size; i < newSize; ++i)
		_arr[i] = val;
	_size = newSize;
}
template<typename T>
inline void FastVector<T>::reserve(int newCapacity)
{
	T* temp = _arr;
	_arr = new T[newCapacity];
	for (int i = 0; i < _size && i < newCapacity; ++i)
		_arr[i] = std::move(temp[i]);
	if (_size > newCapacity)
		_size = newCapacity;
	_capacity = newCapacity;
	delete[] temp;
}
template<typename T>
inline T& FastVector<T>::operator[](int idx)
{
	if (idx >= _size)
		throw std::runtime_error("operator[] out of range FastVector");
	return _arr[idx];
}
template<typename T>
inline const T& FastVector<T>::operator[](int idx) const
{
	if (idx >= _size)
		throw std::runtime_error("operator[] out of range FastVector");
	return _arr[idx];
}