#include <string>
#include <iostream>
#include "Serializer.hpp"

static void show(const std::string& label, Data* ptr)
{
    uintptr_t raw = Serializer::serialize(ptr);
    Data* back = Serializer::deserialize(raw);

    std::cout << "== " << label << std::endl;
    std::cout << "original     : " << ptr << std::endl;
    std::cout << "serialized   : " << raw << std::endl;
    std::cout << "deserialized : " << back << std::endl;
    if (back)
        std::cout << "data         : x=" << back->x << " y=" << back->y << " str=\"" << back->str << "\"" << std::endl;
    std::cout << std::endl;
}

int main()
{
    Data* a = new Data();
    a->x = 42;
    a->y = -7;
    a->str = "hello";
    show("heap object", a);

    Serializer::deserialize(Serializer::serialize(a))->x = 99;
    std::cout << "after modifying, a->x = " << a->x << std::endl << std::endl;
    delete a;

    show("null pointer", 0);

    Data* c = new Data();
    c->x = 1;
    c->y = 0;
    c->str = "first";

    Data* d = new Data();
    d->x = 2;
    d->y = 0;
    d->str = "second";

    show("first object", c);
    show("second object", d);

    delete c;
    delete d;

    Data s;
    s.x = 100;
    s.y = 200;
    s.str = "stack";
    show("stack object", &s);


    Data* m = new Data();
    m->x = 42;
    m->y = -7;
    m->str = "equal";
    Data *n = Serializer::deserialize(Serializer::serialize(m));
    show("equal", m);
    show("equal", n);
    if(m == n)
    	std::cout << "these are equal" << std::endl;
    else
     	std::cout << "these are not equal" << std::endl;

    delete m;


    return 0;
}
