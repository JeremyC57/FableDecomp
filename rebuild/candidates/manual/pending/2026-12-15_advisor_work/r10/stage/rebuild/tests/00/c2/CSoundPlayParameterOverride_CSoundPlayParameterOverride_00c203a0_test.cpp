// Behaviour test for 0x00C203A0 CSoundPlayParameterOverride::CSoundPlayParameterOverride (best-guess name; libpk has no PDB / RTTI).
// FABLE_TEST_LINK_SUBJECT: the constructor runs from the row object. The record's out-of-line constructor (0x00C1BD10) is a fixture here.
// Checks: on pre-filled storage the override mask and both send-fader masks are zero, the parameter record at +8 is constructed exactly
// once at its own address, and its 20 bytes are left to that constructor.
#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#include "libpk/CSoundPlayParameterOverride.h"

static int g_paramCtors;
static const void* g_paramAt;
CSoundPlayParameters::CSoundPlayParameters() { ++g_paramCtors; g_paramAt = this; }

int main(void)
{
    static double storage[sizeof(CSoundPlayParameterOverride) / sizeof(double) + 1];
    unsigned char* raw = (unsigned char*)storage;
    memset(raw, 0xEE, sizeof storage);
    CSoundPlayParameterOverride* o = new (raw) CSoundPlayParameterOverride();
    int ok = sizeof(CSoundPlayParameterOverride) == 0x1c
        && o->WhichParams == 0 && o->WhichGainSendFaders == 0 && o->WhichPitchSendFaders == 0
        && g_paramCtors == 1 && g_paramAt == raw + 8 && (const void*)&o->Params == raw + 8;
    for (int i = 8; i < 0x1c; ++i) ok = ok && raw[i] == 0xEE;
    printf(ok ? "00c203a0_TEST PASS\n" : "00c203a0_TEST FAIL\n");
    return ok ? 0 : 1;
}
