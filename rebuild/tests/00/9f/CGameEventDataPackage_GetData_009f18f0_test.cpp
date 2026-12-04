#define FABLE_RETAIL_CGAMEEVENTDATAPACKAGE
#include "engine/CGameEventDataPackage.h"
#include <stdio.h>
#include <string.h>

static bool check(long start, long count, long length, unsigned salt)
{
    CGameEventDataPackage package;
    unsigned char initial[sizeof(package)];
    unsigned char observed[sizeof(package)];
    unsigned char output[36];
    for (unsigned i = 0; i < 32; ++i)
        initial[i] = static_cast<unsigned char>(salt + i * 37);
    const long end = (start + length) % 32;
    memcpy(initial + 32, &length, sizeof(length));
    memcpy(initial + 36, &start, sizeof(start));
    memcpy(initial + 40, &end, sizeof(end));
    memcpy(&package, initial, sizeof(package));
    memset(output, 0xA7, sizeof(output));

    package.GetData(count, output + 2);

    for (unsigned i = 0; i < sizeof(output); ++i) {
        unsigned char expected = 0xA7;
        if (i >= 2 && i < 2 + count)
            expected = initial[(start + i - 2) % 32];
        if (output[i] != expected)
            return false;
    }
    const long remaining = length - count;
    const long next = (start + count) % 32;
    memcpy(initial + 32, &remaining, sizeof(remaining));
    memcpy(initial + 36, &next, sizeof(next));
    memcpy(observed, &package, sizeof(observed));
    return memcmp(initial, observed, sizeof(initial)) == 0;
}

int main()
{
    unsigned cases = 0;
    for (long start = 0; start < 32; ++start) {
        for (long count = 0; count <= 32; ++count) {
            for (long length = count; length <= 32; ++length) {
                if (!check(start, count, length, cases))
                    return 1;
                ++cases;
            }
        }
    }
    printf("009f18f0_TEST PASS %u\n", cases);
    return 0;
}