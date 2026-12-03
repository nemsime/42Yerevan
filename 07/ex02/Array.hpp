#ifndef ARRAY_HPP
#define ARRAY_HPP

#include <stdexcept>

template <typename T>
class Array {
    private:
        T* arr;
        unsigned int length;
    public:
        Array() : arr(0), length(0){}
        Array(unsigned int n) : arr(new T[n]()), length(n) {}
        Array(const Array& other) {
            length = other.length;
            arr = new T[length];
            try {
                for (unsigned int i = 0; i < length; i++) {
                    arr[i] = other.arr[i];
                }
            } catch (...) {
                delete[] arr;
                throw;
            }
        }
        Array& operator=(const Array& other){
            if (this != &other) {
                Array copy(other);
                T* temp = arr;
                arr = copy.arr;
                copy.arr = temp;
                unsigned int tempLength = length;
                length = copy.length;
                copy.length = tempLength;
            }
            return *this;
        }
        T& operator[](unsigned int index) {
            if (index >= length) {
                throw std::out_of_range("Index out of range");
            }
            return arr[index];
        }
        const T& operator[](unsigned int index) const {
            if (index >= length) {
                throw std::out_of_range("Index out of range");
            }
            return arr[index];
        }
        unsigned int size() const { return length; }
        ~Array() {delete[] arr;}
};

#endif
