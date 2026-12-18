#ifndef EASYFIND_HPP
#define EASYFIND_HPP

#include <algorithm>
#include <stdexcept>

template <typename T>

typename T::iterator easyfind(T& vec, int value) {
    typename T::iterator it = std::find(vec.begin(), vec.end(), value);
    if (it != vec.end()) {
        return it;
    } else {
        throw std::runtime_error("Value not found");
    }
}

#endif