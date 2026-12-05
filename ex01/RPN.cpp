#include "RPN.hpp"
#include <climits>
#include <stdexcept>
#include <iostream>

RPN::RPN()
{
}

RPN::RPN(const RPN& other) : _stack(other._stack)
{
}

RPN& RPN::operator=(const RPN& other)
{
	if (this != &other)
		this->_stack = other._stack;
	return *this;
}

RPN::~RPN()
{
}

void RPN::execute(const std::string& argv)
{
	for (size_t i = 0; i < argv.size(); i++)
	{
		if (argv[i] == ' ')
			continue;
		else if (argv[i] == '+' || argv[i] == '*' || argv[i] == '/' || argv[i] == '-')
		{
			if (_stack.size() <= 1)
				throw std::invalid_argument("Error");
			int x = _stack.back();
			_stack.pop_back();
			int y = _stack.back();
			_stack.pop_back();
			if (argv[i] == '+')
			{
				long r = static_cast<long>(y) + static_cast<long>(x);
				if (r > INT_MAX || r < INT_MIN)
					throw std::invalid_argument("Error");
				_stack.push_back(r);
			}
			else if (argv[i] == '-')
			{
				long r = static_cast<long>(y) - static_cast<long>(x);
				if (r > INT_MAX || r < INT_MIN)
					throw std::invalid_argument("Error");
				_stack.push_back(r);
			}
			else if (argv[i] == '*')
			{
				long r = static_cast<long>(y) * static_cast<long>(x);
				if (r > INT_MAX || r < INT_MIN)
					throw std::invalid_argument("Error");
				_stack.push_back(r);
			}
			else if (argv[i] == '/')
			{
				if (x == 0)
					throw std::invalid_argument("Error");
				long r = static_cast<long>(y) / static_cast<long>(x);
				if (r > INT_MAX || r < INT_MIN)
					throw std::invalid_argument("Error");
				_stack.push_back(r);
			}
		}
		else if (argv[i] >= '0' && argv[i] <= '9')
		{
			if (i + 1 < argv.size() && argv[i + 1] >= '0' && argv[i + 1] <= '9')
				throw std::invalid_argument("Error");
			_stack.push_back(argv[i] - '0');
		}
		else
			throw std::invalid_argument("Error");
	}
}

void RPN::check()
{
	if (_stack.size() != 1)
		throw std::invalid_argument("Error");
}

void RPN::print()
{
	int x = _stack.back();
	std::cout << x << std::endl;
}
