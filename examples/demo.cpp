#include "skip_list.hpp"

#include <iostream>

int main() {
    SkipList list(0.5, 11);

    for (long long key : {12, 10, 11, 3}) {
        list.insert(key);
        list.print();
        std::cout << "\n";
    }

    for (long long key : {2, 7, 3, 10, 11, 12, 28}) {
        std::cout << "search " << key << ": " << list.search(key) << "\n";
    }
    std::cout << "\n";

    for (long long key : {11, 3, 12, 10}) {
        list.remove(key);
        std::cout << "after removing " << key << "\n";
        list.print();
        std::cout << "\n";
    }

    return 0;
}
