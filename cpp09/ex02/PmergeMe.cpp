#include "PmergeMe.hpp"
#include <climits>
#include <cstddef>
#include <cstdio>
#include <ctime>
#include <deque>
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

static int Jacobsthal(int n)
{
    // base case
    if (n == 0)
        return 0;

    // base case
    if (n == 1)
        return 1;

    // recursive step.
    return Jacobsthal(n - 1) + 2 * Jacobsthal(n - 2);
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
	main.push_back(pending[0]);
	int border;
	for(size_t a = 1; a < pending.size(); a++)
	{
		border = Jacobsthal(a);
		if(border >= pending.size())
			border = Jacobsthal(a-1);
	}
	
}

double PmergeMe::ft_vect()
{
	std::clock_t start = std::clock();

	std::vector<std::vector<int> > group;
	for(size_t i = 0; i < _v.size(); i++)
	{
		std::vector<int> push;
		push.push_back(_v[i].at(0));
		group.push_back(push);
	}

	sort_vect(group);

	std::clock_t end = std::clock();
	double us = static_cast<double>(end - start) * 1000000.0 / CLOCKS_PER_SEC;
	return us;
}


static void sort_q(std::deque<std::deque<int> >& groups)
{
	
}



double PmergeMe::ft_q()
{
	std::clock_t start = std::clock();
	


	std::deque<std::deque<int> > group;
	for(size_t i = 0; i < _v.size(); i++)
	{
		std::deque<int> push;
		push.push_back(_q[i].at(0));
		group.push_back(push);
	}

	sort_q(group);
	


	std::clock_t end = std::clock();
	double us = static_cast<double>(end - start) * 1000000.0 / CLOCKS_PER_SEC;
	return us;
}