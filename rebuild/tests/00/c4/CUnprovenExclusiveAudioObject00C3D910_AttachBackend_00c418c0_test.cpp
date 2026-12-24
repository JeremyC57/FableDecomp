// CCoda3DSource::AllocateVoice on the row's own source: buffer and result pointer pass through, with the 3D records and the system flags of g_SalCaps.
#include <stdio.h>
#include "../src/compiled/00/c4/CUnprovenExclusiveAudioObject00C3D910_AttachBackend_00c418c0.cpp"
_CCAPS g_SalCaps;
static const void *g_this, *g_buffer, *g_hardware, *g_software; static unsigned int g_system; static CSalVoice* g_voice = (CSalVoice*)0x1230;
int CCodaSource::AllocateVoice(const CSalBuffer* buffer, unsigned int system, const _CVOICECAPS& hardware, const _CVOICECAPS& software, CSalVoice** voice)
{ g_this = this; g_buffer = buffer; g_system = system; g_hardware = &hardware; g_software = &software; *voice = g_voice; return -9; }
struct Source : CCoda3DSource { int Call(const CSalBuffer* buffer, CSalVoice** voice) { return CCoda3DSource::AllocateVoice(buffer, voice); } };
int main()
{
    static double memory[80]; Source* source = (Source*)memory;                 // no constructor: the row reads no member
    g_SalCaps.ffSystem = 0x18;
    CSalVoice* voice = 0; const CSalBuffer* buffer = (const CSalBuffer*)&memory[70];
    int ok = source->Call(buffer, &voice) == -9;
    ok &= voice == g_voice && g_this == source && g_buffer == buffer && g_system == 0x18;
    ok &= g_hardware == &g_SalCaps.HW3DVoice && g_software == &g_SalCaps.SW3DVoice;
    if (!ok) { printf("00c418c0_TEST FAIL\n"); return 1; }
    printf("00c418c0_TEST PASS\n"); return 0;
}
