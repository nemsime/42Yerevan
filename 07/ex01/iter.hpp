#ifndef ITER_HPP
#define ITER_HPP

template <typename T, typename F>
void iter(T* arr, const unsigned int len, void (*func)(F&)) {
    for (unsigned int i = 0; i < len; i++) {
        func(arr[i]);
    }
}

#endif