#include "easyfind.hpp"
#include <iostream>
#include <list>
#include <vector>

int main() {
    std::vector<int> numbers;
    numbers.push_back(4);
    numbers.push_back(8);
    numbers.push_back(4);

    std::vector<int>::iterator found = easyfind(numbers, 4);
    if (found != numbers.begin()) {
        std::cout << "FAIL: first occurrence in vector" << std::endl;
        return 1;
    }
    std::cout << "PASS: first occurrence in vector: " << *found << std::endl;

    std::list<int> values;
    values.push_back(10);
    values.push_back(20);
    std::list<int>::iterator listFound = easyfind(values, 20);
    if (listFound == values.end() || *listFound != 20) {
        std::cout << "FAIL: search in list" << std::endl;
        return 1;
    }
    std::cout << "PASS: search in list: " << *listFound << std::endl;

    try {
        easyfind(numbers, 7);
        std::cout << "FAIL: missing number did not throw" << std::endl;
        return 1;
    } catch (const std::exception& e) {
        std::cout << "PASS: missing number: " << e.what() << std::endl;
    }

    std::vector<int> empty;
    try {
        easyfind(empty, 4);
        std::cout << "FAIL: empty container did not throw" << std::endl;
        return 1;
    } catch (const std::exception& e) {
        std::cout << "PASS: empty container: " << e.what() << std::endl;
    }
    return 0;
}
