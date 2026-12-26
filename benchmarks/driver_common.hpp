#pragma once

#include <chrono>
#include <iostream>
#include <string>

// Reads operations from stdin:
//   n
//   + key    insert
//   - key    remove
//   ? key    search, prints 1 or 0
//
// If argv[1] is --time, prints the elapsed microseconds to stderr.
template <typename Container, typename Insert, typename Remove, typename Search>
int run_driver(int argc, char** argv, Container& container, Insert insert, Remove remove, Search search) {
    const bool report_time = argc > 1 && std::string(argv[1]) == "--time";

    long long operations = 0;
    if (!(std::cin >> operations)) {
        return 1;
    }

    auto start = std::chrono::steady_clock::now();
    while (operations--) {
        char op = 0;
        long long key = 0;
        std::cin >> op >> key;
        if (op == '+') {
            insert(container, key);
        } else if (op == '-') {
            remove(container, key);
        } else {
            std::cout << search(container, key) << "\n";
        }
    }
    auto end = std::chrono::steady_clock::now();

    if (report_time) {
        auto micros = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
        std::cerr << micros << "\n";
    }
    return 0;
}
