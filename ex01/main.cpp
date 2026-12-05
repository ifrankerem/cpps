#include "Span.hpp"
#include <iostream>
#include <vector>
#include <climits>

int main()
{
	std::cout << "SUBJECT MAIN" << std::endl;
	Span sp = Span(5);

	sp.addNumber(6);
	sp.addNumber(3);
	sp.addNumber(17);
	sp.addNumber(9);
	sp.addNumber(11);
	std::cout << sp.shortestSpan() << std::endl;
	std::cout << sp.longestSpan() << std::endl;

	std::cout << "\nFULL SPAN" << std::endl;
	try
	{
		sp.addNumber(42);
	}
	catch (const std::exception &e)
	{
		std::cout << e.what() << std::endl;
	}

	std::cout << "\nNOT ENOUGH NUMBERS" << std::endl;
	Span one(5);
	one.addNumber(1);
	try
	{
		std::cout << one.shortestSpan() << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cout << e.what() << std::endl;
	}

	std::cout << "\nINT LIMITS" << std::endl;
	Span limits(2);
	limits.addNumber(INT_MIN);
	limits.addNumber(INT_MAX);
	std::cout << limits.longestSpan() << std::endl;

	std::cout << "\n10000 NUMBERS WITH addRange" << std::endl;
	std::vector<int> v;
	for (int i = 0; i < 10000; i++)
		v.push_back(i * 3);
	Span big(10000);
	big.addRange(v.begin(), v.end());
	std::cout << "shortest: " << big.shortestSpan() << " (expected 3)"
		<< std::endl;
	std::cout << "longest:  " << big.longestSpan() << " (expected 29997)"
		<< std::endl;

	std::cout << "\naddRange OVER CAPACITY" << std::endl;
	Span small(5);
	try
	{
		small.addRange(v.begin(), v.end());
	}
	catch (const std::exception &e)
	{
		std::cout << e.what() << std::endl;
	}

	std::cout << "\nCOPY" << std::endl;
	Span copy(sp);
	std::cout << copy.shortestSpan() << " " << copy.longestSpan() << std::endl;

	return 0;
}
