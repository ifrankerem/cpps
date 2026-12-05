#include "RPN.hpp"
#include <iostream>
#include <stdexcept>

int main(int argc, char *argv[])
{
	try
	{
		if (argc != 2)
			throw std::invalid_argument("Error");
		RPN a;
		a.execute(argv[1]);
		a.check();
		a.print();
	}
	catch (const std::exception& e)
	{
		std::cerr << e.what() << std::endl;
		return 1;
	}
	return 0;
}
