#include "driver_common.hpp"

#include <set>
#include <string>

int main(int argc, char** argv) {
    std::set<long long> keys;
    return run_driver(
        argc,
        argv,
        keys,
        [](std::set<long long>& keys, long long key) { keys.insert(key); },
        [](std::set<long long>& keys, long long key) { keys.erase(key); },
        [](std::set<long long>& keys, long long key) { return keys.count(key) ? 1 : 0; });
}
