#include "A.hpp"
#include "B.hpp"
#include "C.hpp"
#include <cstdlib>
#include <ctime>
#include <iostream>

int main()
{
    std::cout << "\n========== KNOWN TYPES ==========\n";

    A a;
    B b;
    C c;

    identify(&a);
    identify(a);
    identify(&b);
    identify(b);
    identify(&c);
    identify(c);

    std::cout << "\n========== BASE OBJECT ==========\n";

    Base base;
    identify(&base);
    identify(base);

    std::cout << "\n========== NULL POINTER ==========\n";

    Base* empty = NULL;
    identify(empty);

    std::cout << "\n========== RANDOM OBJECTS ==========\n";

    std::srand(static_cast<unsigned int>(std::time(NULL)));
    for(int i = 0; i < 5; ++i)
    {
        Base* object = generate();
        std::cout << "\nObject " << i + 1 << std::endl;
        identify(object);
        identify(*object);
        delete object;
    }
    return 0;
}
