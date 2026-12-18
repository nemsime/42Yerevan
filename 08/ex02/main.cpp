#include "MutantStack.hpp"
#include <iostream>

int main() {
    MutantStack<int> mstack;
    if (mstack.begin() == mstack.end()) {
        std::cout << "MutantStack is empty." << std::endl;
    } else {
        std::cout << "MutantStack is not empty." << std::endl;
    }
    mstack.push(5);
    mstack.push(17);
    mstack.push(15);
    mstack.push(12);
    mstack.push(27);
    std::cout << mstack.top() << std::endl; // Output: 27
    mstack.pop();
    std::cout << mstack.size() << std::endl; // Output: 4
    std::cout << mstack.top() << std::endl; // Output: 12

    MutantStack<int>::iterator it = mstack.begin();
    MutantStack<int>::iterator ite = mstack.end();
    std::cout << "Elements in MutantStack: ";
    for (; it != ite; ++it) {
        std::cout << *it << " "; // Output: 5 17 15 12
    }
    std::stack<int> s(mstack);
    s.pop();
    std::cout << "\nSize of std::stack after pop: " << s.size() << std::endl; // Output: 3
    std::cout << "Size of MutantStack after pop: " << mstack.size() << std::endl; // Output: 4

    MutantStack<int> mstack2(mstack);
    mstack2.pop();
    std::cout << "top of mstack after popping from mstack2: " << mstack.top() << std::endl; // Output: 12
    std::cout << "top of mstack2 (copy of mstack): " << mstack2.top() << std::endl; // Output: 15

    MutantStack<int> mstack3;
    mstack3.push(99);
    mstack3 = mstack;
    std::cout << "top of mstack3 (assigned from mstack): " << mstack3.top() << " Size: " << mstack3.size() << std::endl; // Output: top 12, size 4
    return 0;
}