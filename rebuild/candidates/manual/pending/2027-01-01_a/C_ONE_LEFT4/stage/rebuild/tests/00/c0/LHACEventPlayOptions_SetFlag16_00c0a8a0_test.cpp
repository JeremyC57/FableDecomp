// Behaviour test of 0x00C0A8A0 LHA::CEventPlayOptions::OverrideGainFaderSend, run on the row's own object.
// The object calls SetMaskBit16; the test defines it, records its four arguments and does what the function in Fable.exe does.
#include <stdio.h>
#include <string.h>
namespace LHA { class CEventPlayOptions { public: void OverrideGainFaderSend(unsigned int index, bool set); }; }   // the row
static unsigned long g_index; static bool g_set; static unsigned short* g_mask; static unsigned short* g_touched; static int g_calls;
void __fastcall SetMaskBit16(unsigned long index, bool set, unsigned short* mask, unsigned short* touched)
{
    g_index = index; g_set = set; g_mask = mask; g_touched = touched; ++g_calls;
    if (index >= 16) return;
    unsigned short bit = (unsigned short)(1 << index); *touched |= bit; if (set) *mask |= bit; else *mask &= (unsigned short)~bit;
}
int main()
{
    unsigned char w[0x60], was[0x60]; int i; for (i = 0; i < 0x60; ++i) was[i] = w[i] = (unsigned char)(i * 7 + 3);
    unsigned short& mask = *(unsigned short*)(w + 0x4c); unsigned short& touched = *(unsigned short*)(w + 0x2a);
    mask = 0x00F0; touched = 0; LHA::CEventPlayOptions* o = (LHA::CEventPlayOptions*)w; bool ok = true;
    o->OverrideGainFaderSend(3, true); ok &= g_index == 3 && g_set && g_mask == &mask && g_touched == &touched && mask == 0x00F8 && touched == 0x0008;
    o->OverrideGainFaderSend(5, false); ok &= g_index == 5 && !g_set && mask == 0x00D8 && touched == 0x0028;
    o->OverrideGainFaderSend(31, true); ok &= g_index == 31 && g_set && mask == 0x00D8 && touched == 0x0028 && g_calls == 3;
    for (i = 0; i < 0x60; ++i) if (i != 0x4c && i != 0x4c + 1 && i != 0x2a && i != 0x2a + 1) ok &= w[i] == was[i];
    printf(ok ? "00c0a8a0_TEST PASS\n" : "00c0a8a0_TEST FAIL\n"); return !ok;
}
