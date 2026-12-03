#include "Array.hpp"
#include <cassert>
#include <iostream>
#include <stdexcept>
#include <string>

class Throwing {
public:
    static int alive;
    static bool fail;
    Throwing() { ++alive; }
    ~Throwing() { --alive; }
    Throwing& operator=(const Throwing&) {
        if (fail) throw std::runtime_error("copy failed");
        return *this;
    }
};
int Throwing::alive = 0;
bool Throwing::fail = false;

int main() {
    Array<int> empty;
    assert(empty.size() == 0);
    Array<int> numbers(3);
    assert(numbers.size() == 3 && numbers[0] == 0 && numbers[2] == 0);
    numbers[0] = 42;
    Array<int> copied(numbers);
    copied[0] = 7;
    assert(numbers[0] == 42 && copied[0] == 7);
    empty = numbers;
    empty[0] = 8;
    assert(numbers[0] == 42 && empty.size() == 3);
    empty = empty;
    assert(empty[0] == 8);
    const Array<int>& readOnly = numbers;
    assert(readOnly.size() == 3 && readOnly[0] == 42);
    bool caught = false;
    try { (void)readOnly[3]; } catch (const std::exception&) { caught = true; }
    assert(caught);
    caught = false;
    try { (void)empty[3]; } catch (const std::exception&) { caught = true; }
    assert(caught);
    Array<std::string> words(1);
    words[0] = "hello";
    assert(words[0] == "hello");
    {
        Array<Throwing> original(2);
        Throwing::fail = true;
        caught = false;
        try { Array<Throwing> failed(original); } catch (const std::exception&) { caught = true; }
        Throwing::fail = false;
        assert(caught && Throwing::alive == 2);
    }
    assert(Throwing::alive == 0);
    std::cout << "Array tests passed" << std::endl;
}
