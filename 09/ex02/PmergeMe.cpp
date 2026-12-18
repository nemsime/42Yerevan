#include "PmergeMe.hpp"
#include <algorithm>
#include <climits>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <time.h>

PmergeMe::Item::Item(int number, std::size_t tag) : value(number), index(tag) {
}

PmergeMe::PmergeMe() {
}

PmergeMe::PmergeMe(const PmergeMe&) {
}

PmergeMe& PmergeMe::operator=(const PmergeMe&) {
    return *this;
}

PmergeMe::~PmergeMe() {
}

int PmergeMe::readPositive(const char* argument) {
    if (*argument == '+')
        ++argument;

    int value = 0;
    for (; *argument; ++argument) {
        if (*argument < '0' || *argument > '9')
            throw std::runtime_error("Error");
        const int digit = *argument - '0';
        if (value > (INT_MAX - digit) / 10)
            throw std::runtime_error("Error");
        value = value * 10 + digit;
    }
    if (value == 0)
        throw std::runtime_error("Error");
    return value;
}

double PmergeMe::nowMicroseconds() {
    timespec now;
    if (clock_gettime(CLOCK_MONOTONIC, &now) != 0)
        throw std::runtime_error("Error");
    return now.tv_sec * 1000000.0 + now.tv_nsec / 1000.0;
}

bool PmergeMe::byValue(const Item& left, const Item& right) {
    return left.value < right.value;
}

void PmergeMe::sortVector(VectorItems& items) {
    if (items.size() < 2)
        return;

    // Each maximum carries its position in this level's adjacent pairs.
    VectorItems maxima;
    maxima.reserve(items.size() / 2);
    for (std::size_t i = 1; i < items.size(); i += 2) {
        if (byValue(items[i], items[i - 1]))
            std::swap(items[i], items[i - 1]);
        maxima.push_back(Item(items[i].value, i));
    }
    sortVector(maxima);

    VectorItems chain;
    chain.reserve(items.size());
    chain.push_back(items[maxima.front().index - 1]);
    for (std::size_t i = 0; i < maxima.size(); ++i)
        chain.push_back(items[maxima[i].index]);

    // Insert pending positions in Jacobsthal batches: 3, 2, 5, 4, 11, ...
    const std::size_t pendingCount = maxima.size() + items.size() % 2;
    std::size_t insertedThrough = 1;
    std::size_t previousBoundary = 1;
    std::size_t boundary = 3;
    while (insertedThrough < pendingCount) {
        const std::size_t batchEnd = std::min(boundary, pendingCount);
        for (std::size_t i = batchEnd; i > insertedThrough; --i) {
            Item pending = items.back();
            std::size_t limit = chain.size();
            if (i <= maxima.size()) {
                const std::size_t partner = maxima[i - 1].index;
                pending = items[partner - 1];
                // Equal values can belong to different pairs, so match by index.
                limit = 0;
                while (chain[limit].index != items[partner].index)
                    ++limit;
            }
            const VectorItems::iterator position =
                std::lower_bound(chain.begin(), chain.begin() + limit, pending, byValue);
            chain.insert(position, pending);
        }
        insertedThrough = batchEnd;
        const std::size_t nextBoundary = boundary + 2 * previousBoundary;
        previousBoundary = boundary;
        boundary = nextBoundary;
    }
    items.swap(chain);
}

void PmergeMe::sortDeque(DequeItems& items) {
    if (items.size() < 2)
        return;

    DequeItems maxima;
    for (std::size_t i = 1; i < items.size(); i += 2) {
        if (byValue(items[i], items[i - 1]))
            std::swap(items[i], items[i - 1]);
        maxima.push_back(Item(items[i].value, i));
    }
    sortDeque(maxima);

    DequeItems chain;
    chain.push_back(items[maxima.front().index - 1]);
    for (std::size_t i = 0; i < maxima.size(); ++i)
        chain.push_back(items[maxima[i].index]);

    const std::size_t pendingCount = maxima.size() + items.size() % 2;
    std::size_t insertedThrough = 1;
    std::size_t previousBoundary = 1;
    std::size_t boundary = 3;
    while (insertedThrough < pendingCount) {
        const std::size_t batchEnd = std::min(boundary, pendingCount);
        for (std::size_t i = batchEnd; i > insertedThrough; --i) {
            Item pending = items.back();
            std::size_t limit = chain.size();
            if (i <= maxima.size()) {
                const std::size_t partner = maxima[i - 1].index;
                pending = items[partner - 1];
                limit = 0;
                while (chain[limit].index != items[partner].index)
                    ++limit;
            }
            const DequeItems::iterator position =
                std::lower_bound(chain.begin(), chain.begin() + limit, pending, byValue);
            chain.insert(position, pending);
        }
        insertedThrough = batchEnd;
        const std::size_t nextBoundary = boundary + 2 * previousBoundary;
        previousBoundary = boundary;
        boundary = nextBoundary;
    }
    items.swap(chain);
}

void PmergeMe::run(int argc, char** argv) const {
    if (argc < 2)
        throw std::runtime_error("Error");

    const std::size_t count = argc - 1;

    const double vectorStart = nowMicroseconds();
    VectorItems vectorResult;
    vectorResult.reserve(count);
    for (int i = 1; i < argc; ++i)
        vectorResult.push_back(Item(readPositive(argv[i]), i - 1));
    sortVector(vectorResult);
    const double vectorTime = nowMicroseconds() - vectorStart;

    const double dequeStart = nowMicroseconds();
    DequeItems dequeResult;
    for (int i = 1; i < argc; ++i)
        dequeResult.push_back(Item(readPositive(argv[i]), i - 1));
    sortDeque(dequeResult);
    const double dequeTime = nowMicroseconds() - dequeStart;

    std::cout << "Before:";
    for (int i = 1; i < argc; ++i)
        std::cout << ' ' << argv[i];
    std::cout << "\nAfter:";
    for (std::size_t i = 0; i < count; ++i)
        std::cout << ' ' << vectorResult[i].value;
    std::cout << '\n';

    std::cout << std::fixed << std::setprecision(3)
              << "Time to process a range of " << count
              << " elements with std::vector : " << vectorTime << " us\n"
              << "Time to process a range of " << count
              << " elements with std::deque : " << dequeTime << " us\n";
}
