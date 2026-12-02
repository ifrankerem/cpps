#include "Array.hpp"
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

#define MAX_VAL 750

template <typename T>
void printArray(std::string const& name, Array<T> const& arr)
{
	std::cout << name << " (size " << arr.size() << "): ";
	for (unsigned int i = 0; i < arr.size(); i++)
		std::cout << "[" << arr[i] << "]";
	std::cout << std::endl;
}

template <typename T>
void tryAccess(std::string const& label, Array<T>& arr, int idx)
{
	try
	{
		arr[idx] = T();
		std::cout << "KO: " << label << " no exception" << std::endl;
	}
	catch (std::exception const& e)
	{
		std::cout << "OK: " << label << " -> " << e.what() << std::endl;
	}
}

static void separator()
{
	std::cout << "----------" << std::endl;
}

int main(void)
{
	separator();
	{
		Array<int> empty;
		std::cout << "size: " << empty.size() << std::endl;
		tryAccess("empty[0]", empty, 0);
	}

	separator();
	{
		Array<int> nums(5);
		printArray("nums", nums);

		Array<std::string> strs(3);
		printArray("strs", strs);

		Array<int> zero(0);
		std::cout << "zero size: " << zero.size() << std::endl;
	}

	separator();
	{
		Array<int> nums(5);
		for (unsigned int i = 0; i < nums.size(); i++)
			nums[i] = i * 10;
		printArray("nums", nums);
	}

	separator();
	{
		Array<int> original(3);
		original[0] = 1;
		original[1] = 2;
		original[2] = 3;

		Array<int> copy(original);
		copy[0] = 99;
		original[2] = 77;

		printArray("original", original);
		printArray("copy    ", copy);
	}

	separator();
	{
		Array<int> small(2);
		Array<int> big(5);
		for (unsigned int i = 0; i < big.size(); i++)
			big[i] = i + 1;

		small = big;
		small[0] = 42;
		printArray("big  ", big);
		printArray("small", small);

		Array<int> tiny(1);
		tiny[0] = 8;
		big = tiny;
		printArray("big  ", big);

		Array<int> empty;
		big = empty;
		printArray("big  ", big);
	}

	separator();
	{
		Array<int> a(3);
		a[0] = 5;
		a[1] = 6;
		a[2] = 7;

		Array<int>& sameA = a;
		a = sameA;
		printArray("a", a);
	}

	separator();
	{
		Array<int> nums(3);
		tryAccess("nums[3]  ", nums, 3);
		tryAccess("nums[100]", nums, 100);
		tryAccess("nums[-1] ", nums, -1);
	}

	separator();
	{
		Array<int> nums(3);
		nums[0] = 4;
		nums[1] = 2;
		nums[2] = 0;

		Array<int> const& constRef = nums;
		std::cout << "constRef[1]     = " << constRef[1] << std::endl;
		std::cout << "constRef.size() = " << constRef.size() << std::endl;
		try
		{
			std::cout << constRef[5] << std::endl;
			std::cout << "KO: constRef[5] no exception" << std::endl;
		}
		catch (std::exception const& e)
		{
			std::cout << "OK: constRef[5] -> " << e.what() << std::endl;
		}
		// constRef[0] = 1;
	}

	separator();
	{
		Array<std::string> words(3);
		words[0] = "hello";
		words[1] = "42";
		words[2] = "world";

		Array<std::string> copy = words;
		copy[1] = "copy";
		printArray("words", words);
		printArray("copy ", copy);
	}

	separator();
	{
		Array<Array<int> > grid(2);
		grid[0] = Array<int>(2);
		grid[1] = Array<int>(3);
		grid[1][2] = 9;

		std::cout << "grid.size()    = " << grid.size() << std::endl;
		std::cout << "grid[0].size() = " << grid[0].size() << std::endl;
		std::cout << "grid[1].size() = " << grid[1].size() << std::endl;
		std::cout << "grid[1][2]     = " << grid[1][2] << std::endl;
	}

	separator();
	{
		Array<int> numbers(MAX_VAL);
		int* mirror = new int[MAX_VAL];
		srand(time(NULL));
		for (int i = 0; i < MAX_VAL; i++)
		{
			const int value = rand();
			numbers[i] = value;
			mirror[i] = value;
		}
		{
			Array<int> tmp = numbers;
			Array<int> test(tmp);
		}
		bool same = true;
		for (int i = 0; i < MAX_VAL; i++)
		{
			if (mirror[i] != numbers[i])
				same = false;
		}
		std::cout << (same ? "OK" : "KO") << std::endl;
		delete[] mirror;
	}

	return 0;
}
