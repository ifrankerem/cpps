#include "easyfind.hpp"
#include <iostream>
#include <vector>
#include <list>
#include <deque>
#include <iterator>

int main()
{
	int arr[] = {4, 8, 15, 16, 23, 42, 8};

	std::cout << "VECTOR" << std::endl;
	std::vector<int> v(arr, arr + 7);
	try
	{
		std::cout << "found " << *easyfind(v, 15) << std::endl;
		std::cout << "first 8 at index "
			<< std::distance(v.begin(), easyfind(v, 8)) << std::endl;
		std::cout << *easyfind(v, 99) << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cout << "99: " << e.what() << std::endl;
	}

	std::cout << "\nLIST" << std::endl;
	std::list<int> l(arr, arr + 7);
	try
	{
		std::cout << "found " << *easyfind(l, 42) << std::endl;
		std::cout << *easyfind(l, 0) << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cout << "0: " << e.what() << std::endl;
	}

	std::cout << "\nDEQUE" << std::endl;
	std::deque<int> d(arr, arr + 7);
	try
	{
		std::cout << "found " << *easyfind(d, 4) << std::endl;
		std::cout << *easyfind(d, -1) << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cout << "-1: " << e.what() << std::endl;
	}

	std::cout << "\nEMPTY VECTOR" << std::endl;
	std::vector<int> empty;
	try
	{
		std::cout << *easyfind(empty, 1) << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cout << "1: " << e.what() << std::endl;
	}

	std::cout << "\nCONST VECTOR" << std::endl;
	const std::vector<int> cv(arr, arr + 7);
	std::cout << "found " << *easyfind(cv, 23) << std::endl;

	return 0;
}
