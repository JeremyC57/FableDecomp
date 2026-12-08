// CFloatDiffuser::Create(unsigned int samplesPerSecond, void*& memory, int* bytes) -- size pass (no memory): give both allpass sections the prime length nearest above 1051 / 337 samples at 48 kHz scaled to the rate; memory pass: carve both buffers from the block and advance it; always add both buffers' bytes to *bytes
// Leaf: ?Create@CFloatDiffuser@@QAEXIAAPAXPAH@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C75050, 232 bytes, thiscall, `ret 0Ch`; calls the same-TU static isPrime 0x00C74EE0 four times
//   with the candidate in ebx (`or ebx,1 ; call ; add ebx,2 ; call`), the register convention VC7.1 gives a static whose every call it
//   sees in the TU.
// Name: GameCODA SDK 2.10 CodeView public ?Create@CFloatDiffuser@@QAEXIAAPAXPAH@Z (engine/CFloatDiffuser.h, FABLE_RETAIL_CFLOATDIFFUSER_CREATE);
//   its one caller is CFloatReverbDspEngine::CreateComponents 0x00C6A460 (landed; call at 0x00C6A5B3). The catalog's
//   CQ_GuildTrainingSkillScript_InitializePrimeHashTables and the hand444 CStereoDelayLine::Allocate are descriptive.
// Text: the landed TU-mate 0x00C74EE0's file verbatim (isPrime, nearestPrime, Create): isPrime's register convention exists only when
//   Create's calls are compiled with it, so both rows carry the TU's three functions.
// Debt (R3, EXTRA_RULES 2026-11-27 step 3): the landed isPrime row 0x00C74EE0 (global_isPrime_00c74ee0.cpp) also defines this
//   Create strongly (its object needs Create's calls for isPrime's ebx convention); the pair links once only in object mode
//   (owner 2026-11-24). isPrime / nearestPrime are static here (internal), so this object adds no duplicate of them.
// Pick-any: none NEQ. The emitted CFloatAllpassSection inlines SetLength / GetLength / SetBuffer have no binding or owner at HEAD;
//   the internal isPrime copy is EQ to 0x00C74EE0 (95 bytes, rel32 masked); the leaf references only isPrime.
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