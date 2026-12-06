#include "PmergeMe.hpp"
#include <algorithm>
#include <climits>
#include <ctime>
#include <iostream>
#include <stdexcept>
#include <utility>

PmergeMe::PmergeMe()
{
}

PmergeMe::PmergeMe(const PmergeMe& other) : sorted_vector(other.sorted_vector), sorted_deque(other.sorted_deque), _input(other._input)
{
}

PmergeMe& PmergeMe::operator=(const PmergeMe& other)
{
	if (this != &other)
	{
		this->_input = other._input;
		this->sorted_deque = other.sorted_deque;
		this->sorted_vector = other.sorted_vector;
	}
	return *this;
}

PmergeMe::~PmergeMe()
{
}

void PmergeMe::parse(int argc, char **argv)
{
	if (argc < 2)
		throw std::invalid_argument("Error");
	_input.clear();
	for (int i = 1; i < argc; i++)
	{
		const std::string s(argv[i]);
		if (s.empty())
			throw std::invalid_argument("Error");
		long val = 0;
		for (size_t j = 0; j < s.size(); j++)
		{
			if (s[j] < '0' || s[j] > '9')
				throw std::invalid_argument("Error");
			val = val * 10 + (s[j] - '0');
			if (val > INT_MAX)
				throw std::invalid_argument("Error");
		}
		if (val == 0)
			throw std::invalid_argument("Error");
		_input.push_back(static_cast<int>(val));
	}
}

size_t PmergeMe::getSize() const
{
	return _input.size();
}

void PmergeMe::printSortedVector()
{
	for (size_t i = 0; i < sorted_vector.size(); i++)
	{
		if (i != 0)
			std::cout << " ";
		std::cout << sorted_vector[i];
	}
}

static void sort_vect(std::vector<int>& v)
{
	if (v.size() <= 1)
		return;

	std::vector<std::pair<int, int> > pairs;
	for (size_t i = 0; i + 1 < v.size(); i += 2)
	{
		if (v[i] < v[i + 1])
			pairs.push_back(std::make_pair(v[i + 1], v[i]));
		else
			pairs.push_back(std::make_pair(v[i], v[i + 1]));
	}

	std::vector<int> bigger;
	for (size_t i = 0; i < pairs.size(); i++)
		bigger.push_back(pairs[i].first);

	sort_vect(bigger);

	std::vector<int> pending;
	for (size_t i = 0; i < bigger.size(); i++)
	{
		size_t j = 0;
		while (pairs[j].first != bigger[i])
			j++;
		pending.push_back(pairs[j].second);
		pairs.erase(pairs.begin() + j);
	}
	if (v.size() % 2 == 1)
		pending.push_back(v.back());

	std::vector<int> main(bigger);
	main.insert(main.begin(), pending[0]);

	std::vector<size_t> pos;
	for (size_t i = 0; i < pending.size(); i++)
		pos.push_back(i + 1);

	size_t low_border = 1;
	size_t high_border = 3;
	while (low_border < pending.size())
	{
		size_t start = std::min(high_border, pending.size());
		for (size_t i = start; i > low_border; i--)
		{
			std::vector<int>::iterator it = std::lower_bound(main.begin(), main.begin() + pos[i - 1], pending[i - 1]);
			size_t left = it - main.begin();
			main.insert(it, pending[i - 1]);
			for (size_t k = 0; k < pos.size(); k++)
				if (pos[k] >= left)
					pos[k]++;
		}
		size_t new_border = high_border + 2 * low_border;
		low_border = high_border;
		high_border = new_border;
	}
	v = main;
}

double PmergeMe::ft_vect()
{
	std::clock_t start = std::clock();

	std::vector<int> numbers(_input.begin(), _input.end());
	sort_vect(numbers);
	sorted_vector = numbers;

	std::clock_t end = std::clock();
	double us = static_cast<double>(end - start) * 1000000.0 / CLOCKS_PER_SEC;
	return us;
}

static void sort_q(std::deque<int>& v)
{
	if (v.size() <= 1)
		return;

	std::deque<std::pair<int, int> > pairs;
	for (size_t i = 0; i + 1 < v.size(); i += 2)
	{
		if (v[i] < v[i + 1])
			pairs.push_back(std::make_pair(v[i + 1], v[i]));
		else
			pairs.push_back(std::make_pair(v[i], v[i + 1]));
	}

	std::deque<int> bigger;
	for (size_t i = 0; i < pairs.size(); i++)
		bigger.push_back(pairs[i].first);

	sort_q(bigger);

	std::deque<int> pending;
	for (size_t i = 0; i < bigger.size(); i++)
	{
		size_t j = 0;
		while (pairs[j].first != bigger[i])
			j++;
		pending.push_back(pairs[j].second);
		pairs.erase(pairs.begin() + j);
	}
	if (v.size() % 2 == 1)
		pending.push_back(v.back());

	std::deque<int> main(bigger);
	main.insert(main.begin(), pending[0]);

	std::deque<size_t> pos;
	for (size_t i = 0; i < pending.size(); i++)
		pos.push_back(i + 1);

	size_t low_border = 1;
	size_t high_border = 3;
	while (low_border < pending.size())
	{
		size_t start = std::min(high_border, pending.size());
		for (size_t i = start; i > low_border; i--)
		{
			std::deque<int>::iterator it = std::lower_bound(main.begin(), main.begin() + pos[i - 1], pending[i - 1]);
			size_t left = it - main.begin();
			main.insert(it, pending[i - 1]);
			for (size_t k = 0; k < pos.size(); k++)
				if (pos[k] >= left)
					pos[k]++;
		}
		size_t new_border = high_border + 2 * low_border;
		low_border = high_border;
		high_border = new_border;
	}
	v = main;
}

double PmergeMe::ft_q()
{
	std::clock_t start = std::clock();

	std::deque<int> numbers(_input.begin(), _input.end());
	sort_q(numbers);
	sorted_deque = numbers;

	std::clock_t end = std::clock();
	double us = static_cast<double>(end - start) * 1000000.0 / CLOCKS_PER_SEC;
	return us;
}
