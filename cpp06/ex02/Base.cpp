#include "Base.hpp"
#include <cstdlib>
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"
#include <iostream>
#include <exception>

Base::~Base()
{
}


Base* generate()
{
	int random_nbr = std::rand() % 3;

	Base *x;
	if(random_nbr == 0)
		x = new A();
	else if(random_nbr == 1)
		x = new B();
	else
		x = new C();
	return x;
}

void identify(Base *p)
{
	if (dynamic_cast<A*>(p))
		std::cout << "A" << std::endl;
	else if (dynamic_cast<B*>(p))
		std::cout << "B" << std::endl;
	else if (dynamic_cast<C*>(p))
		std::cout << "C" << std::endl;
	else
		std::cout << "Unknown type" << std::endl;
}

void identify(Base &p)
{
	try {

		A &a = dynamic_cast<A&>(p);
		(void)a;

		std::cout << "A" << std::endl;

	} 
	catch (std::exception&) {

		try {
			B& b = dynamic_cast<B&>(p);
			(void)b;
			std::cout << "B" << std::endl;
		
		} catch (std::exception&) {
			try {
				C& c = dynamic_cast<C&>(p);
				(void)c;
				std::cout << "C" << std::endl;
			} catch (std::exception&) {
				std::cout << "Unknown type" << std::endl;
			}
		}
	}
}