// 00c75050 test: CFloatDiffuser::Create -- size pass adds both prime-length buffers (967 + 311 floats at 44.1 kHz, 1051 + 337 at 48 kHz) to *bytes; memory pass carves both and advances the block.
#include <stdio.h>
#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#define FABLE_RETAIL_CFLOATDIFFUSER_CREATE
#define FABLE_RETAIL_CFLOATALLPASSSECTION_CLEAR
#define FABLE_RETAIL_CFLOATDIFFUSER_PRIME
#include "engine/CFloatDiffuser.h"
#define FABLE_RETAIL_REVERBMATH_ORIGINAL_DS_FTOI_PASS26
#include "engine/ReverbMath.h"
#include <math.h>
#pragma intrinsic(sqrt)

static bool isPrime(unsigned int n)
{
    if (n <= 3)
        goto prime;
    if ((n & 1) == 0)
        return false;
    for (unsigned int divisor = 3; ; divisor += 2) {
        if (divisor >= static_cast<unsigned int>(ds_ftoi(static_cast<float>(sqrt(static_cast<float>(n)))) + 1))
            return true;
        if (n % divisor == 0)
            return false;
    }
prime:
    return true;
}

static unsigned int nearestPrime(unsigned int n)
{
    unsigned int candidate = n | 1;
    while (!isPrime(candidate))
        candidate += 2;
    return candidate;
}

void CFloatDiffuser::Create(unsigned int samplesPerSecond, void*& memory, int* bytes)
{
    if (!memory) {
        m_allpass[0].SetLength(nearestPrime(samplesPerSecond * 1051 / 48000));
        m_allpass[1].SetLength(nearestPrime(samplesPerSecond * 337 / 48000));
    } else {
        m_allpass[0].SetBuffer(static_cast<float*>(memory));
        memory = static_cast<float*>(memory) + m_allpass[0].GetLength();
        m_allpass[1].SetBuffer(static_cast<float*>(memory));
        memory = static_cast<float*>(memory) + m_allpass[1].GetLength();
    }
    *bytes += (m_allpass[0].GetLength() + m_allpass[1].GetLength()) * sizeof(float);
}
CFloatAllpassSection::~CFloatAllpassSection() { }
CFloatDiffuser::~CFloatDiffuser() { }
int main()
{
    int ok = 1;
    static float block[4096];
    CFloatDiffuser* d = new CFloatDiffuser;
    void* mem = 0;
    int bytes = 8;
    d->Create(44100, mem, &bytes);
    if (bytes != 8 + (967 + 311) * 4 || mem != 0) ok = 0;
    mem = block;
    d->Create(44100, mem, &bytes);
    if ((float*)mem != block + 967 + 311) ok = 0;
    if (bytes != 8 + 2 * (967 + 311) * 4) ok = 0;
    CFloatDiffuser* e = new CFloatDiffuser;
    void* none = 0;
    int b2 = 0;
    e->Create(48000, none, &b2);
    if (b2 != (1051 + 337) * 4) ok = 0;
    printf(ok ? "00c75050_TEST PASS\n" : "00c75050_TEST FAIL\n");
    return ok ? 0 : 1;
}