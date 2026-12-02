#include "iter.hpp"
#include <iostream>
#include <string>

template <typename T>
void print(T const& x)
{
	std::cout << x << " ";
}

template <typename T>
void doubleIt(T& x)
{
	x = x + x;
}

void addOne(int& x)
{
	x += 1;
}

void printChar(char const& c)
{
	std::cout << "[" << c << "]";
}

int main(void)
{
	int			nums[] = {1, 2, 3, 4, 5};
	const int	constNums[] = {10, 20, 30};
	std::string	words[] = {"ab", "cd", "ef"};
	char		letters[] = {'4', '2'};

	std::cout << "----------" << std::endl;
	iter(nums, 5, print<int>);
	std::cout << std::endl;

	std::cout << "----------" << std::endl;
	iter(nums, 5, addOne);
	iter(nums, 5, print<int>);
	std::cout << std::endl;

	std::cout << "----------" << std::endl;
	iter(nums, 5, doubleIt<int>);
	iter(nums, 5, print<int>);
	std::cout << std::endl;

	std::cout << "----------" << std::endl;
	iter(constNums, 3, print<int>);
	std::cout << std::endl;
	// iter(constNums, 3, addOne);

	std::cout << "----------" << std::endl;
	iter(nums, 5, print<const int>);
	std::cout << std::endl;

	std::cout << "----------" << std::endl;
	iter(words, 3, doubleIt<std::string>);
	iter(words, 3, print<std::string>);
	std::cout << std::endl;

	std::cout << "----------" << std::endl;
	iter(letters, 2, printChar);
	std::cout << std::endl;

	std::cout << "----------" << std::endl;
	iter(nums, 0, print<int>);
	std::cout << std::endl;

	std::cout << "----------" << std::endl;
	iter(nums, 5, print);
	std::cout << std::endl;
	iter(constNums, 3, print);
	std::cout << std::endl;

	return 0;
}
