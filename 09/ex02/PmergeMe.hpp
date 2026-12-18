#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <cstddef>
#include <deque>
#include <vector>

class PmergeMe {
public:
    PmergeMe();
    PmergeMe(const PmergeMe&);
    PmergeMe& operator=(const PmergeMe&);
    ~PmergeMe();

    void run(int argc, char** argv) const;

private:
    struct Item {
        int value;
        std::size_t index;

        Item(int value, std::size_t index);
    };

    typedef std::vector<Item> VectorItems;
    typedef std::deque<Item> DequeItems;

    static int readPositive(const char* argument);
    static double nowMicroseconds();
    static bool byValue(const Item& left, const Item& right);
    static void sortVector(VectorItems& items);
    static void sortDeque(DequeItems& items);
};

#endif
