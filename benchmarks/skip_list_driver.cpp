#include "driver_common.hpp"
#include "skip_list.hpp"

#include <string>

int main(int argc, char** argv) {
    SkipList list;
    return run_driver(
        argc,
        argv,
        list,
        [](SkipList& list, long long key) { list.insert(key); },
        [](SkipList& list, long long key) { list.remove(key); },
        [](SkipList& list, long long key) { return list.search(key) ? 1 : 0; });
}
