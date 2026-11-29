#include "PmergeMe.hpp"
#include <algorithm>
#include <climits>
#include <cstddef>
#include <cstdio>
#include <ctime>
#include <deque>
#include <iostream>
#include <iterator>
#include <queue>
#include <stdexcept>
#include <vector>

PmergeMe::PmergeMe()
{
}

PmergeMe::PmergeMe(const PmergeMe& other)
{
    *this = other;
}

PmergeMe& PmergeMe::operator=(const PmergeMe& other)
{
    if (this != &other)
    {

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
	for(size_t i = 0; i < sorted_vector.size(); i++)
	{
 		if(i != 0 )
   			std::cout << " ";
		std::cout << sorted_vector[i].at(0);

	}
}


static void sort_vect(std::vector<std::vector<int> >& groups)
{
	if(groups.size() <= 1)
		return;

	std::vector<int> remainer;
	std::vector<std::vector<int> > bigger;
	for(size_t i = 0; i < groups.size()- 1; i = i+2)
	{
		std::vector<int> push;
		if(groups[i+1].back() > groups[i].back())
		{
			for(size_t j = 0; j < groups[i].size();j++)
				push.push_back(groups[i].at(j));
			for(size_t j = 0; j < groups[i+1].size();j++)
				push.push_back(groups[i+1].at(j));
		}
		else
		{
			for(size_t j = 0; j < groups[i].size();j++)
				push.push_back(groups[i+1].at(j));
			for(size_t j = 0; j < groups[i+1].size();j++)
				push.push_back(groups[i].at(j));
		}
		bigger.push_back(push);
	}

	if(groups.size() % 2 == 1)
		remainer = groups[groups.size() - 1];

	sort_vect(bigger);

	std::vector<std::vector<int> > pending;
	std::vector<std::vector<int> > main;
	for(size_t i = 0; i < bigger.size(); i++)
	{
		std::vector<int> a;
		std::vector<int> b;
		
		for(size_t j = 0; j < bigger[i].size(); j++)
		{
			if(j < bigger[i].size() / 2)
				b.push_back(bigger[i].at(j));
			else
				a.push_back(bigger[i].at(j));
		}
		pending.push_back(b);
		main.push_back(a);
	}
	
	main.insert(main.begin(),pending[0]);
	size_t low_border = 1;
	size_t high_border = 3;
	while(low_border < pending.size())
	{
		size_t start = high_border;
		if(high_border > pending.size())
			start = pending.size();
		for(size_t i = start; i > low_border; i--)
		{
			size_t left = 0;
			size_t right = main.size();
			while(left < right)
			{
				size_t mid = (left + right) / 2;
				if(main[mid].back() < pending[i-1].back())
					left = mid + 1;
				else
					right = mid;
			}
			main.insert(main.begin() + left, pending[i-1]); // it shifted beacuse of adding pending[0]
		}	 
		size_t new_border = high_border + 2 * low_border;
		low_border = high_border;
		high_border = new_border;
	}
	if(!remainer.empty())
	{
		size_t left = 0;
		size_t right = main.size();
		while(left < right)
		{
			size_t mid = (left + right) / 2;
			if(main[mid].back() < remainer.back())
				left = mid + 1;
			else
				right = mid;
		}
		main.insert(main.begin() + left, remainer);
	}
	groups = main;
}

double PmergeMe::ft_vect()
{
	std::clock_t start = std::clock();

	std::vector<std::vector<int> > group;
	for(size_t i = 0; i < _input.size(); i++)
	{
		std::vector<int> push;
		push.push_back(_input.at(i));
		group.push_back(push);
	}

	sort_vect(group);
	sorted_vector = group;
	
	std::clock_t end = std::clock();
	double us = static_cast<double>(end - start) * 1000000.0 / CLOCKS_PER_SEC;
	return us;
}


static void sort_q(std::deque<std::deque<int> >& groups)
{
	if(groups.size() <= 1)
		return;

	std::deque<int> remainer;
	std::deque<std::deque<int> > bigger;
	for(size_t i = 0; i < groups.size()- 1; i = i+2)
	{
		std::deque<int> push;
		if(groups[i+1].back() > groups[i].back())
		{
			for(size_t j = 0; j < groups[i].size();j++)
				push.push_back(groups[i].at(j));
			for(size_t j = 0; j < groups[i+1].size();j++)
				push.push_back(groups[i+1].at(j));
		}
		else
		{
			for(size_t j = 0; j < groups[i].size();j++)
				push.push_back(groups[i+1].at(j));
			for(size_t j = 0; j < groups[i+1].size();j++)
				push.push_back(groups[i].at(j));
		}
		bigger.push_back(push);
	}

	if(groups.size() % 2 == 1)
		remainer = groups[groups.size() - 1];

	sort_q(bigger);

	std::deque<std::deque<int> > pending;
	std::deque<std::deque<int> > main;
	for(size_t i = 0; i < bigger.size(); i++)
	{
		std::deque<int> a;
		std::deque<int> b;
		
		for(size_t j = 0; j < bigger[i].size(); j++)
		{
			if(j < bigger[i].size() / 2)
				b.push_back(bigger[i].at(j));
			else
				a.push_back(bigger[i].at(j));
		}
		pending.push_back(b);
		main.push_back(a);
	}
	
	main.insert(main.begin(),pending[0]);
	size_t low_border = 1;
	size_t high_border = 3;
	while(low_border < pending.size())
	{
		size_t start = high_border;
		if(high_border > pending.size())
			start = pending.size();
		for(size_t i = start; i > low_border; i--)
		{
			size_t left = 0;
			size_t right = main.size();
			while(left < right)
			{
				size_t mid = (left + right) / 2;
				if(main[mid].back() < pending[i-1].back())
					left = mid + 1;
				else
					right = mid;
			}
			main.insert(main.begin() + left, pending[i-1]); // it shifted beacuse of adding pending[0]
		}	 
		size_t new_border = high_border + 2 * low_border;
		low_border = high_border;
		high_border = new_border;
	}
	if(!remainer.empty())
	{
		size_t left = 0;
		size_t right = main.size();
		while(left < right)
		{
			size_t mid = (left + right) / 2;
			if(main[mid].back() < remainer.back())
				left = mid + 1;
			else
				right = mid;
		}
		main.insert(main.begin() + left, remainer);
	}
	groups = main;
}



double PmergeMe::ft_q()
{
	std::clock_t start = std::clock();
	


	std::deque<std::deque<int> > group;
	for(size_t i = 0; i < _input.size(); i++)
	{
		std::vector<int> push;
		push.push_back(_input.at(i));
		group.push_back(push);
	}

	sort_q(group);
	sorted_deque = group;

	std::clock_t end = std::clock();
	double us = static_cast<double>(end - start) * 1000000.0 / CLOCKS_PER_SEC;
	return us;
}