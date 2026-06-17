#include <iostream>
#include "cuckoo_hashing.h"

int main()
{
    auto hash1 = [](int n) -> int {
        return n * 67;
    };

    auto hash2 = [](int n) -> int {
        return n * 67 + 69'420;
    };

    cuckoo_hashing<int, 100, decltype(hash1), decltype(hash2)> ch{hash1, hash2};

    for (int i = 0; i < 10; ++i)
        ch.insert(i);

    for (int i = -1; i < 11; ++i)
        std::cout << ch.contains(i);
}