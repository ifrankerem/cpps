#include "PmergeMe.hpp"
#include <iostream>
#include <stdexcept>
#include <iomanip>

int main(int argc, char *argv[]){

	try 
	{
		PmergeMe a;
		a.parse(argc, argv);
		size_t size = a.getSize();
		double vect_t = a.ft_vect();
		double q_t = a.ft_q();

		std::cout << "Before: ";
		for(int i = 1; i < argc ; i++ )
		{
			if (i != 1)
				std::cout << " ";
			std::cout << argv[i];
		}
		std::cout << std::endl;
		std::cout << "After: ";
		a.printSortedVector();
		// std::cout << std::endl; //TODO remove later
		// std::cout << "After: "; //TODO remove later
		// a.printSortedVector(); //TODO remove later
	 	std::cout << std::endl;
		std::cout << "Time to process a range of " << size << " elements with std::vector : " << std::fixed << std::setprecision(5) << vect_t << " us" << std::endl;
		std::cout << "Time to process a range of " << size << " elements with std::deque : " << std::fixed << std::setprecision(5) << q_t << " us" << std::endl;
		
	}
	catch (const std::exception& e) 
	{
		std::cerr << e.what() << std::endl;
		return 1;
	}
	
}