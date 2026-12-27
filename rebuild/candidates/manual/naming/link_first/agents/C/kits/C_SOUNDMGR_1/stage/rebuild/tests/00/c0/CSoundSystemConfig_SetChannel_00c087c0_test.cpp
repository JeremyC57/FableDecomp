// LHA::CInitialiseMusicOptions::SetGainSendFader: the call to SetMaskBit16 gets the fader, the flag, the gain word and no second word.
#include "../src/compiled/00/c0/CSoundSystemConfig_SetChannel_00c087c0.cpp"
#include <cstdio>
static unsigned long g_bit = 0; static bool g_set = false; static unsigned short* g_words = 0; static unsigned short* g_touched = 0; static int g_calls = 0;
void __fastcall SetMaskBit16(unsigned long bit, bool set, unsigned short* words, unsigned short* touched)
{
    g_bit = bit; g_set = set; g_words = words; g_touched = touched; ++g_calls;
    if (set) *words |= (unsigned short)(1 << bit); else *words &= (unsigned short)~(1 << bit);
}
LHA::CInitialiseMusicOptions::CInitialiseMusicOptions() { GainSendFaders = 0; PitchSendFaders = 0; }
#define CHECK(x) if (!(x)) { std::printf("00c087c0_TEST FAIL: %s\n", #x); return 1; }
int main()
{
    LHA::CInitialiseMusicOptions o; g_touched = &o.PitchSendFaders;
    o.SetGainSendFader(5, true);
    CHECK(g_calls == 1 && g_bit == 5 && g_set && g_words == &o.GainSendFaders && g_touched == 0);
    CHECK(o.GainSendFaders == 0x20 && o.PitchSendFaders == 0);
    o.SetGainSendFader(5, false);
    CHECK(g_calls == 2 && !g_set && o.GainSendFaders == 0);
    std::printf("00c087c0_TEST PASS\n");
    return 0;
}
