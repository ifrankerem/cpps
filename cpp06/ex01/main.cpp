#include <string>
#include <iostream>
#include "Serializer.hpp"

static int passed = 0;
static int failed = 0;

void check(const std::string& label, bool ok)
{
    if (ok) {
        std::cout << "[PASS] " << label << std::endl;
        ++passed;
    } else {
        std::cout << "[FAIL] " << label << std::endl;
        ++failed;
    }
}

int main()
{
    // 1. heap object round-trip
    Data* a = new Data();
    a->x = 42;
    a->y = -7;
    a->str = "hello";

    uintptr_t raw = Serializer::serialize(a);
    Data* b = Serializer::deserialize(raw);

    check("heap pointer round-trip", a == b);
    check("heap x value preserved", b->x == 42);
    check("heap y value preserved", b->y == -7);
    check("heap string value preserved", b->str == "hello");

    b->x = 99;
    check("modification through deserialized pointer is visible", a->x == 99);

    delete a;

    // 2. null pointer
    Data* n = 0;
    uintptr_t raw0 = Serializer::serialize(n);
    Data* dn = Serializer::deserialize(raw0);
    check("null pointer round-trip", dn == 0);

    // 3. multiple distinct objects
    Data* c = new Data();
    c->x = 1;
    c->str = "first";
    Data* d = new Data();
    d->x = 2;
    d->str = "second";

    uintptr_t rc = Serializer::serialize(c);
    uintptr_t rd = Serializer::serialize(d);

    check("distinct objects stay distinct",
          Serializer::deserialize(rc) != Serializer::deserialize(rd));
    check("first object value preserved",
          Serializer::deserialize(rc)->x == 1);
    check("second object value preserved",
          Serializer::deserialize(rd)->x == 2);

    delete c;
    delete d;

    // 4. stack object
    Data s;
    s.x = 100;
    s.y = 200;
    s.str = "stack";

    Data* ps = Serializer::deserialize(Serializer::serialize(&s));
    check("stack pointer round-trip", ps == &s);
    check("stack string value preserved", ps->str == "stack");

    // 5. empty string
    Data* e = new Data();
    e->x = 0;
    e->y = 0;
    e->str = "";

    uintptr_t re = Serializer::serialize(e);
    check("empty string preserved", Serializer::deserialize(re)->str == "");

    delete e;

    std::cout << std::endl
              << passed << " passed, " << failed << " failed" << std::endl;

    if (failed == 0)
        return 0;
    return 1;
}
