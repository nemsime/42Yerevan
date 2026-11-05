#include "Serializer.hpp"
#include <iostream>

int main()
{
    std::cout << "\n========== SERIALIZATION ==========\n";

    Data data = {"Mar", 42};
    Data* original = &data;
    uintptr_t raw = Serializer::serialize(original);
    Data* restored = Serializer::deserialize(raw);

    std::cout << "Original pointer: " << original << std::endl;
    std::cout << "Serialized integer: " << raw << std::endl;
    std::cout << "Restored pointer: " << restored << std::endl;
    std::cout << "Same pointer: " << std::boolalpha
        << (original == restored) << std::endl;
    if(original != restored)
        return 1;

    std::cout << "\n========== RESTORED DATA ==========\n";

    std::cout << "Restored data: " << restored->name
        << ", " << restored->value << std::endl;
    if(restored->name != "Mar" || restored->value != 42)
        return 1;

    std::cout << "\n========== CHANGE THROUGH POINTER ==========\n";

    restored->value = 100;
    std::cout << "Original value after change: " << data.value << std::endl;
    return data.value == 100 ? 0 : 1;
}
