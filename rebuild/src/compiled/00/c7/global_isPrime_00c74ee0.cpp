// Leaf: ?isPrime@@YA_NI@Z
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
