// The actual separately compiled public owner expands nearestPrime and calls
// the private isPrime in the same SDK translation unit.
#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#define FABLE_RETAIL_CFLOATDIFFUSER_CREATE
#include "engine/CFloatDiffuser.h"
#include <stdio.h>
#include <string.h>
#include <new>

CFloatDiffuser::~CFloatDiffuser() {}
CFloatAllpassSection::~CFloatAllpassSection() {}

static unsigned int referenceLength(unsigned int samples, unsigned int delay)
{
    unsigned int n = (samples * delay / 48000) | 1;
    for (;; n += 2) {
        unsigned int factor;
        // With the default x87 rounding mode, the SDK rounds odd square roots
        // down at the half-integer tie. Its square divisor is therefore excluded.
        for (factor = 3; factor * factor < n; factor += 2)
            if (n % factor == 0)
                break;
        if (factor * factor >= n)
            return n;
    }
}

static unsigned int wordAt(const CFloatDiffuser& diffuser, unsigned int offset)
{
    unsigned int result;
    memcpy(&result, reinterpret_cast<const unsigned char*>(&diffuser) + offset, sizeof(result));
    return result;
}

static float arena[12000];

static bool checkRate(unsigned int rate)
{
    union {
        unsigned int alignment;
        unsigned char storage[sizeof(CFloatDiffuser)];
    } instance;
    memset(instance.storage, 0x55, sizeof(instance.storage));
    CFloatDiffuser* diffuser = new(instance.storage) CFloatDiffuser;
    unsigned int first = referenceLength(rate, 1051);
    unsigned int second = referenceLength(rate, 337);
    unsigned int count = first + second;
    if (count + 2 > sizeof(arena) / sizeof(arena[0]))
        return false;
    int bytes = 17;
    void* memory = 0;
    diffuser->Create(rate, memory, &bytes);
    bool good = !memory && bytes == static_cast<int>(17 + count * sizeof(float)) &&
        wordAt(*diffuser, 12) == first && wordAt(*diffuser, 28) == second &&
        wordAt(*diffuser, 16) == 0x55555555 && wordAt(*diffuser, 32) == 0x55555555;
    for (unsigned int i = 0; i <= count + 1; ++i)
        arena[i] = 9.5f;
    memory = arena + 1;
    bytes = -4;
    diffuser->Create(rate, memory, &bytes);
    good = good && memory == arena + 1 + count && bytes == static_cast<int>(count * sizeof(float)) - 4 &&
        wordAt(*diffuser, 8) == reinterpret_cast<unsigned int>(arena + 1) &&
        wordAt(*diffuser, 24) == reinterpret_cast<unsigned int>(arena + 1 + first) &&
        wordAt(*diffuser, 16) == 0 && wordAt(*diffuser, 32) == 0 &&
        arena[0] == 9.5f && arena[count + 1] == 9.5f;
    for (unsigned int j = 1; j <= count; ++j)
        if (arena[j] != 0.0f)
            good = false;
    diffuser->~CFloatDiffuser();
    return good;
}

int main()
{
    for (unsigned int rate = 0; rate < 10000; rate += 13)
        if (!checkRate(rate))
            { printf("unexpected result at %u Hz\n",rate); return 1; }
    if (referenceLength(400, 1051) != 9 || referenceLength(1120, 1051) != 25)
        return 3;
    const unsigned int rates[] = {11025, 22050, 32000, 44100, 48000, 96000, 192000};
    for (unsigned int i = 0; i < sizeof(rates)/sizeof(rates[0]); ++i)
        if (!checkRate(rates[i]))
            return 2;
    puts("00c74ee0_TEST PASS 777 integer-model rates, with both public Create phases and guard checks");
    return 0;
}
