#include "skip_list.hpp"

#include <cstdlib>
#include <iostream>
#include <random>
#include <set>
#include <string>

namespace {

int failures = 0;

void expect(bool condition, const std::string& message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << "\n";
        ++failures;
    }
}

}  // namespace

int main() {
    SkipList list(0.5, 42);
    std::set<long long> expected;

    expect(list.empty(), "new list is empty");
    expect(!list.search(1), "missing key is absent");

    for (long long key : {5, 1, 9, 1, 7, 3}) {
        bool inserted = list.insert(key);
        bool first_time = expected.insert(key).second;
        expect(inserted == first_time, "insert return value matches std::set");
    }

    expect(list.min() == 1, "minimum key is 1");

    for (long long key = 0; key <= 10; ++key) {
        expect(list.search(key) == (expected.count(key) > 0), "search matches std::set");
    }

    list.remove(1);
    expected.erase(1);
    expect(list.min() == 3, "minimum updates after deleting the old minimum");
    list.remove(100);
    expect(!list.search(1), "removed key stays absent");

    std::mt19937 rng(123);
    std::uniform_int_distribution<int> key_dist(1, 200);
    std::uniform_int_distribution<int> op_dist(0, 2);

    for (int i = 0; i < 5000; ++i) {
        int op = op_dist(rng);
        long long key = key_dist(rng);
        if (op == 0) {
            expect(list.insert(key) == expected.insert(key).second, "random insert");
        } else if (op == 1) {
            list.remove(key);
            expected.erase(key);
        } else {
            expect(list.search(key) == (expected.count(key) > 0), "random search");
        }

        expect(list.empty() == expected.empty(), "empty flag matches std::set");
        if (!expected.empty()) {
            expect(list.min() == *expected.begin(), "minimum matches std::set");
        }
    }

    for (long long key : expected) {
        expect(list.search(key), "remaining key is present");
    }

    if (failures != 0) {
        std::cerr << failures << " check(s) failed\n";
        return EXIT_FAILURE;
    }

    std::cout << "All correctness checks passed\n";
    return EXIT_SUCCESS;
}
