#include "whatever.hpp"
#include <iostream>
#include <string>

int main()
{
    int a = 2;
    int b = 876;
    std::string c = "Hello";
    std::string d = "pnduk";

    std::cout << "before swap c = " << c << ", d = " << d << std::endl;
    ::swap(c, d);
    std::cout << "after swap c = " << c << ", d = " << d << std::endl;

    std::cout << "before swap a = " << a << ", b = " << b << std::endl;
    ::swap(a, b);
    std::cout << "after swap a = " << a << ", b = " << b << std::endl;

    std::cout << "min(22, 92) = " << ::min(22, 92) << std::endl;
    std::cout << "max(22, 92) = " << ::max(22, 92) << std::endl;

    std::cout << "min(c, d) = " << ::min(c, d) << std::endl;
    std::cout << "max(c, d) = " << ::max(c, d) << std::endl;

    int e = 2;
    int f = 2;
    std::cout << "address min: " << &::min(e, f) << " address max: " << &::max(e, f) << std::endl;
    std::cout << "address f: " << &f << " address f: " << &f << std::endl;
}
