#include "Span.hpp"
#include <stdexcept>
#include <algorithm>
#include <climits>
#include <cstddef>

Span::Span(unsigned int N) : _N(N) {}

Span::Span(const Span& other)
    : _N(other._N), _numbers(other._numbers) {}

Span& Span::operator=(const Span& other) {
    if (this != &other) {
        _N = other._N;
        _numbers = other._numbers;
    }
    return *this;
}

Span::~Span() {}

void Span::addNumber(int number) {
    if (_numbers.size() >= _N) {
        throw std::runtime_error("Cannot add more numbers, capacity reached");
    }
    _numbers.push_back(number);
}


long Span::shortestSpan() {
    if (_numbers.size() < 2)
        throw std::runtime_error("Not enough numbers to find a span");
    std::sort(_numbers.begin(), _numbers.end());
    long minSpan = LONG_MAX;
    for (std::size_t i = 0 ; i < _numbers.size() - 1; i++) {
        std::size_t j = i + 1;
        long diff = static_cast<long>(_numbers[j]) - static_cast<long>(_numbers[i]);
        if (diff < minSpan)
            minSpan = diff;
    }
    return minSpan;
}

long Span::longestSpan() {
    if (_numbers.size() < 2)
        throw std::runtime_error("Not enough numbers to find a span");
    return static_cast<long>(*std::max_element(_numbers.begin(), _numbers.end())) - static_cast<long>(*std::min_element(_numbers.begin(), _numbers.end()));
}