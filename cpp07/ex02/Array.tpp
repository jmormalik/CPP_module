#pragma once

#include "Array.hpp"

template<typename T>
inline Array<T>::Array() : _data(NULL), _size(0) {}

template<typename T>
inline Array<T>::~Array() { delete[] _data; }

template<typename T>
inline Array<T>::Array(unsigned int n)
{
	_data = new T[n]();
	_size = n;
}

template<typename T>
inline Array<T>::Array(const Array & obj)
{
	_data = new T[obj._size]();
	_size = obj._size;
	for (unsigned int i = 0; i < _size; i++)
		_data[i] = obj._data[i];
}

template<typename T>
inline Array<T> & Array<T>::operator=(const Array & obj)
{
	if (this == &obj)
		return *this;
	delete[] _data;
	_data = new T[obj._size]();
	_size = obj._size;
	for (unsigned int i = 0; i < _size; i++)
		_data[i] = obj._data[i];
	return *this;
}

template <typename T>
T& Array<T>::operator[](unsigned int i)
{
	if (i >= _size)
		throw std::exception();
	return _data[i];
}
template <typename T>
const T& Array<T>::operator[](unsigned int i) const
{
	if (i >= _size)
		throw std::exception();
	return _data[i];
}

template<typename T>
inline unsigned int Array<T>::size() const
{
	return _size;
}
