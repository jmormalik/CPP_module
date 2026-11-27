#pragma once

#include <stdexcept>
template <typename T>
class Array
{
	private:
		T* _data;
		unsigned int _size;
	public:
		Array();
		~Array();
		Array(unsigned int n);
		Array(const Array &obj);
		Array& operator=(const Array& obj);
		T& operator[](unsigned int i);
		const T& operator[] (unsigned int i) const;
		unsigned int size() const;
};

#include "Array.tpp"