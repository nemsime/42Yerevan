#ifndef SPAN_HPP
#define SPAN_HPP

#include <vector>

class Span {
    public:
        Span(unsigned int N);
        Span(const Span& other);
        Span& operator=(const Span& other);
        ~Span();
        void addNumber(int number);
        long shortestSpan();
        long longestSpan();
        template <typename T>
        void addNumbers(T begin, T end);
    private:
        unsigned int _N;
        std::vector<int> _numbers;
};

template <typename T>
void Span::addNumbers(T begin, T end) {
    for (T it = begin; it != end; ++it) {
        addNumber(*it);
    }
}

#endif
