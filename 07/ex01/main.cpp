    #include "iter.hpp"
    #include <iostream>
    #include <string>

    void func(int &x){
        x += 1;
    }

    void f_func(const int &x){
        std::cout << x << " ";
    }

    template <typename T>
    void printElement(const T &value) {
        std::cout << value << " ";
    }

    int main(){
        int arr[] = {1, 2, 3, 4, 5};
        iter(arr, 5, func);
        for(int i = 0; i < 5; i++){
            std::cout << arr[i] << " ";
        }
        std::cout << std::endl;
        iter(arr, 5, f_func);
        std::cout << std::endl;
        const int arr2[] = {10, 20, 30, 40, 50};
        iter(arr2, 5, f_func);
        std::cout << std::endl;
        const std::string words[] = {"hello", "42"};
        iter(words, 2, printElement<std::string>);
        iter(words, 0, printElement<std::string>);
        std::cout << std::endl;
        return 0;
    }
