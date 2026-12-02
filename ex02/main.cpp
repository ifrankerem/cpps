#include "Array.hpp"
#include <iostream>
#include <string>

template <typename T>
void printArray(std::string const& name, Array<T> const& arr)
{
	std::cout << name << " (size " << arr.size() << "): ";
	for (unsigned int i = 0; i < arr.size(); i++)
		std::cout << "[" << arr[i] << "]";
	std::cout << std::endl;
}

template <typename T>
void tryAccess(Array<T>& arr, int idx)
{
	try
	{
		arr[idx] = T();
	}
	catch (std::exception const& e)
	{
		std::cout << "index " << idx << ": " << e.what() << std::endl;
	}
}

int main(void)
{
	std::cout << "----------" << std::endl;
	Array<int> empty;
	printArray("empty", empty);
	tryAccess(empty, 0);

	std::cout << "----------" << std::endl;
	Array<int> nums(5);
	printArray("nums", nums);
	Array<std::string> strs(3);
	printArray("strs", strs);

	std::cout << "----------" << std::endl;
	Array<int> original(3);
	for (unsigned int i = 0; i < original.size(); i++)
		original[i] = i + 1;
	Array<int> copy(original);
	copy[0] = 99;
	printArray("original", original);
	printArray("copy    ", copy);

	std::cout << "----------" << std::endl;
	Array<int> small(2);
	Array<int> big(5);
	for (unsigned int i = 0; i < big.size(); i++)
		big[i] = i + 1;
	small = big;
	small[0] = 42;
	printArray("big  ", big);
	printArray("small", small);
	small = small;
	printArray("small", small);

	std::cout << "----------" << std::endl;
	tryAccess(nums, 5);
	tryAccess(nums, -1);

	std::cout << "----------" << std::endl;
	Array<int> const& constRef = original;
	std::cout << "constRef[1] = " << constRef[1] << std::endl;
	// constRef[0] = 1;

	std::cout << "----------" << std::endl;
	Array<int>* temp = new Array<int>(original);
	delete temp;
	printArray("original", original);

	return 0;
}
