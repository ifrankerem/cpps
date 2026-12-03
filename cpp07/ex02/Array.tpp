#ifndef ARRAY_TPP
#define ARRAY_TPP

#include "Array.hpp"
#include <stdexcept>

template <typename T>
Array<T>::Array() : _size(0), _arr(NULL) {}

template <typename T>
Array<T>::Array(unsigned int n) : _size(n), _arr(new T[n]()) {}

template <typename T>
Array<T>::Array(const Array& other) : _size(0), _arr(NULL)
{
	*this = other;
}

template <typename T>
Array<T>& Array<T>::operator=(const Array& other)
{
	if (this != &other)
	{
		T *arr2 = new T[other._size];
		for(size_t i = 0; i < other._size; i++)
			arr2[i] = other._arr[i];
		delete [] (_arr);
		_size = other._size;
		_arr = arr2;
	}
	return *this;
}

template <typename T>
T& Array<T>::operator[](unsigned int i)
{
	if(i >= _size)
		throw std::out_of_range("Out of bounds!");
	return _arr[i];
}

template <typename T>
const T& Array<T>::operator[](unsigned int i) const
{
	if(i >= _size)
		throw std::out_of_range("Out of bounds!");
	return _arr[i];
}

template <typename T>
size_t Array<T>::size() const
{
	return(_size);
}

template <typename T>
Array<T>::~Array()
{
	delete[](_arr);
}

#endif
