#include "Span.hpp"
#include <exception>
#include <iostream>

static bool rejectsMissingSpans(Span& span)
{
    try {
        span.shortestSpan();
        return false;
    } catch (const std::exception&) {
    }
    try {
        span.longestSpan();
        return false;
    } catch (const std::exception&) {
        return true;
    }
}

int main()
{
    Span sp = Span(5);
    sp.addNumber(6);
    sp.addNumber(3);
    sp.addNumber(17);
    sp.addNumber(9);
    sp.addNumber(11);
    const long shortest = sp.shortestSpan();
    const long longest = sp.longestSpan();
    if (shortest != 2 || longest != 14) {
        std::cout << "FAIL: expected spans of 2 and 14" << std::endl;
        return 1;
    }
    std::cout << shortest << std::endl;
    std::cout << longest << std::endl;
    std::vector<int> numbers;
    numbers.push_back(1);
    numbers.push_back(5);
    numbers.push_back(8);

    try {
        sp.addNumbers(numbers.begin(), numbers.end());
        std::cout << "FAIL: adding to a full Span did not throw" << std::endl;
        return 1;
    } catch (const std::exception& e) {
        std::cout << "Exception: " << e.what() << std::endl;
    }

    Span small(2);
    if (!rejectsMissingSpans(small)) {
        std::cout << "FAIL: empty Span must throw" << std::endl;
        return 1;
    }
    small.addNumber(-7);
    if (!rejectsMissingSpans(small)) {
        std::cout << "FAIL: Span with one number must throw" << std::endl;
        return 1;
    }
    std::cout << "PASS: empty Span and Span with one number" << std::endl;

    const int count = 10000;
    std::vector<int> largeNumbers;
    for (int i = count - 1; i >= 0; --i)
        largeNumbers.push_back(3 * (i - count / 2));

    Span large(count);
    large.addNumbers(largeNumbers.begin(), largeNumbers.end());
    if (large.shortestSpan() != 3 || large.longestSpan() != 3L * (count - 1)) {
        std::cout << "FAIL: incorrect spans for 10000 numbers" << std::endl;
        return 1;
    }
    std::cout << "PASS: 10000 numbers added using an iterator range" << std::endl;

    return 0;
}
