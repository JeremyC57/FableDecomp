// Funclet 0x01210E95 test: the parent 0x00C0AF90 source and behaviour test (the funclet has no code of its own; its bytes come from the
// parent TU); own pass pattern.
// CAudioParamBlock::GetGainTarget(unsigned long index) -- slot 1 of the libpk audio parameter block (table 0x012B1E84): under the
//   global libpk lock, the target of ramped gain index (wrapped into [-pi, pi) when the gain is an angle), 0.0 for index >= 16.
// Leaf: ?GetGainTarget@CAudioParamBlock@@UAEMK@Z
// Flags: /EHsc
#define FABLE_RETAIL_AUDIOPARAMBLOCK_GAIN_READERS
#include "libpk/CAudioParamBlock.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_settingsLock;          // 0x0143BB14

float CAudioParamBlock::GetGainTarget(unsigned long index)
{
    PKCProtectionInstance lock(&g_settingsLock);
    if (index >= 16)
        return 0.0f;
    CRampedParam& gain = m_gains[index];
    const float value = gain.m_target;
    return gain.m_bAngle ?
        (value >= 3.1415927410125732f ? value - 6.2831854820251465f :
         (value < -3.1415927410125732f ? value + 6.2831854820251465f : value)) : value;
}

// ---- behaviour test (R-WFM4-1): the row body above, verbatim, on the shared libpk headers; the externals it calls are
// instrumented stubs (the lock guard records enter / leave order and the section it was handed).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fail;
static void check(int ok, const char* what) { if (!ok) { ++g_fail; printf("FAIL %s\n", what); } }
static int g_sectionsBuilt;
PKCCriticalSection::PKCCriticalSection() { memset(m_section, 0, sizeof(m_section)); ++g_sectionsBuilt; }
PKCCriticalSection::~PKCCriticalSection() {}
PKCCriticalSection g_settingsLock;
static int g_events[8], g_nevents, g_held;
static CAudioParamBlock* g_block; static unsigned long g_poke = 99; static float g_pokeValue;
PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* section) : m_pSection(section), m_tick(0x1234)
{
    check(section == &g_settingsLock, "guard is handed the global lock");
    check(!g_held, "guard not re-entered");
    g_held = 1; if (g_nevents < 8) g_events[g_nevents++] = 1;
    if (g_poke < 16) g_block->m_gains[g_poke].m_target = g_pokeValue;   // a write made under the lock must be the one read
}
PKCProtectionInstance::~PKCProtectionInstance()
{
    check(g_held && m_pSection == &g_settingsLock && m_tick == 0x1234, "guard released once, intact");
    g_held = 0; if (g_nevents < 8) g_events[g_nevents++] = 2;
}
void CAudioParamBlock::SetSlot(unsigned long, void*, void*) { check(0, "slot 0 not called"); }
float CAudioParamBlock::GetGainValue(unsigned long) { check(0, "slot 2 not called"); return -1.0f; }
static float expect(float v, bool angle)
{
    if (angle && v >= 3.1415927410125732f) return (float)((double)v - (double)6.2831854820251465f);
    if (angle && v < -3.1415927410125732f) return (float)((double)v + (double)6.2831854820251465f);
    return v;
}
int main()
{
    static CAudioParamBlock block;
    CAudioParamBlock* slot = &block;                 // called through the table (slot 1)
    g_block = &block;
    for (int f = 0; f < 8; ++f) block.m_pitchFactors[f] = 77.0f + f;   // the words past the 16 gains: an out-of-range read shows
    const float in[] = {0.0f, 0.5f, -0.5f, 3.0f, -3.0f, 3.1415927410125732f, -3.1415927410125732f, 3.5f, -3.5f, 6.0f, -6.0f, 100.0f};
    const int nin = sizeof(in) / sizeof(in[0]);
    int cases = 0;
    for (unsigned long i = 0; i < 20; ++i)
        for (int angle = 0; angle < 2; ++angle)
            for (int k = 0; k < nin; ++k)
                for (int poke = 0; poke < 2; ++poke) {
                    for (int j = 0; j < 16; ++j) {
                        memset(&block.m_gains[j], 0, sizeof(block.m_gains[j]));
                        block.m_gains[j].m_value = 1000.0f + j;          // the current value must not be read
                        block.m_gains[j].m_target = in[(k + j) % nin];
                        block.m_gains[j].m_bAngle = angle != 0;
                    }
                    g_poke = poke ? i : 99; g_pokeValue = in[(k + 5) % nin];
                    g_nevents = 0;
                    const float want = i < 16 ? expect(poke ? g_pokeValue : in[(k + (int)i) % nin], angle != 0) : 0.0f;
                    const float got = slot->GetGainTarget(i);
                    check(got == want, "returned value");
                    check(g_nevents == 2 && g_events[0] == 1 && g_events[1] == 2 && !g_held, "lock taken then released, once");
                    for (int j = 0; j < 16; ++j)
                        check(block.m_gains[j].m_value == 1000.0f + j && block.m_gains[j].m_bAngle == (angle != 0), "no write to the block");
                    ++cases;
                }
    for (int f = 0; f < 8; ++f) check(block.m_pitchFactors[f] == 77.0f + f, "pitch factors untouched");
    check(block.GetGainTarget(0xffffffffUL) == 0.0f, "huge index reads 0");
    check(cases == 20 * 2 * 12 * 2, "case count");
    check(g_sectionsBuilt == 1, "one global section");
    if (g_fail) { printf("01210e95_TEST FAIL %d\n", g_fail); return 1; }
    printf("01210e95_TEST PASS %d\n", cases);
    return 0;
}
