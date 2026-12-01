#include <iostream>
#include <cstdlib>
#include <ctime>
#include "Base.hpp"
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"

int main()
{
    std::srand(std::time(NULL));

    A a;
    B b;
    C c;
    std::cout << "== with pointer" << std::endl;
    identify(&a);
    identify(&b);
    identify(&c);

    std::cout << "== with reference" << std::endl;
    identify(a);
    identify(b);
    identify(c);

    std::cout << "== generate()" << std::endl;
    for (int i = 0; i < 5; ++i)
    {
        Base* p = generate();
        std::cout << "pointer: ";
        identify(p);
        std::cout << "reference: ";
        identify(*p);
        delete p;
    }

    std::cout << "== NULL" << std::endl;
    identify(NULL);

    return 0;
}
