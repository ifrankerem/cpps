#include "Span.hpp"
#include <algorithm>
#include <numeric>
#include <stdexcept>
#include <vector>

Span::Span() : _capacity(0)
{
}

Span::Span(const unsigned int &n) : _capacity(n)
{
	this->_container.reserve(n);
}

Span::Span(const Span& other) : _capacity(other._capacity), _container(other._container)
{
}

Span& Span::operator=(const Span& other)
{
	if (this != &other)
	{
		this->_capacity = other._capacity;
		this->_container = other._container;
	}
	return *this;
}

Span::~Span()
{
}

void Span::addNumber(const int &value)
{
	if (this->_container.size() >= this->_capacity)
		throw std::length_error("You reached the capacity!");
	this->_container.push_back(value);
}

long Span::shortestSpan() const
{
	if (this->_container.size() <= 1)
		throw std::length_error("Not enough numbers to find a span");
	std::vector<long> sorted(this->_container.begin(), this->_container.end());
	std::sort(sorted.begin(), sorted.end());
	std::adjacent_difference(sorted.begin(), sorted.end(), sorted.begin());
	return *std::min_element(sorted.begin() + 1, sorted.end());
}

long Span::longestSpan() const
{
	if (this->_container.size() <= 1)
		throw std::length_error("Not enough numbers to find a span");
	std::vector<int>::const_iterator it_max = std::max_element(this->_container.begin(), this->_container.end());
	std::vector<int>::const_iterator it_min = std::min_element(this->_container.begin(), this->_container.end());
	return static_cast<long>(*it_max) - static_cast<long>(*it_min);
}
