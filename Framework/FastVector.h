#pragma once
#include <stdexcept>
/// <summary>
/// FastVector vs std::vector
/// 1억개 push_back => 1650ms vs 8195ms
/// (clear하고 1000개 push_back)를 10만번 => 674ms vs 7881ms
/// 1억번 [] 호출 => 316ms vs 378ms
/// 1억번 push_back, clear, 다시 1억번 push_back => 2259ms vs 16201ms
/// 10만개 push_back, 앞에서부터 erase => 21621ms vs 368ms
/// </summary>
/// <typeparam name="T"></typeparam>
template<typename T>
class FastVector
{
public:
	FastVector(int cnt, const T& val);
	FastVector(int cnt, T&& val);
	FastVector(int capacity = 1000);
	~FastVector();
	FastVector(const FastVector& other);
	FastVector(FastVector&& other) noexcept;
	FastVector& operator=(const FastVector& other);
	FastVector& operator=(FastVector&& other) noexcept;
	void push_back(T&& val);
	void push_back(const T& val);
	void insert(int at, T&& val);
	void insert(int at, const T& val);
	void erase(int at);
	int size() const;
	bool empty() const;
	void clear();
	void resize(int newSize, const T& val);
	void resize(int newSize, T&& val);
	void reserve(int newCapacity);
	T& operator[](int idx);
	T* raw() { return _arr; }
	const T& operator[](int idx) const;
	const T* raw() const { return _arr; }
	T* begin() { return _arr; }
	const T* begin() const { return _arr; }
	T* end() { return _arr + _size; }
	const T* end() const { return _arr + _size; }
private:
	T* _arr = nullptr;
	int _capacity = 0;
	int _size = 0;
};

template<typename T>
inline FastVector<T>::FastVector(int cnt, const T& val) : _capacity(cnt), _size(cnt)
{
	_arr = new T[_capacity];
	for (int i = 0; i < cnt; ++i)
		_arr[i] = val;
}
template<typename T>
inline FastVector<T>::FastVector(int cnt, T&& val) : _capacity(cnt), _size(cnt)
{
	_arr = new T[_capacity];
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
inline FastVector<T>::FastVector(const FastVector<T>& other) : _capacity(other._capacity), _size(other._size)
{
	_arr = new T[_capacity];
	for (int i = 0; i < _size; ++i)
		_arr[i] = other._arr[i];
}
template<typename T>
inline FastVector<T>::FastVector(FastVector<T>&& other) noexcept : _arr(other._arr), _capacity(other._capacity), _size(other._size)
{
	other._arr = nullptr;
	other._capacity = other._size = 0;
}
template<typename T>
inline FastVector<T>& FastVector<T>::operator=(const FastVector<T>& other)
{
	delete[] _arr;
	_capacity = other._capacity;
	_size = other._size;
	_arr = new T[_capacity];
	for (int i = 0; i < _size; ++i)
		_arr[i] = other._arr[i];
	return *this;
}
template<typename T>
inline FastVector<T>& FastVector<T>::operator=(FastVector<T>&& other) noexcept
{
	delete[] _arr;
	_capacity = other._capacity;
	_size = other._size;
	_arr = other._arr;
	other._arr = nullptr;
	other._capacity = other._size = 0;
	return *this;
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
inline bool FastVector<T>::empty() const
{
	return _size == 0;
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