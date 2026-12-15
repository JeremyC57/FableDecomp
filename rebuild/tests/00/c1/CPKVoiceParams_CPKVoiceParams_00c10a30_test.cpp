// Behaviour test for 0x00C10A30 CPKVoiceParams::CPKVoiceParams (advisor kit r10). The row's own unit is included (no pasted copy): the
// constructor is the inline body of the shared libpk/CPKVoiceParams.h. The two out-of-line member constructors (0x00C203A0 override at +0,
// 0x00C20390 position at +0x30) are fixtures. On 0xEE-filled storage: each member constructor runs once at its own offset, the scalars are
// zero except the two 1.0f scales (gain +0x24, pitch +0x28), WhichCallbacks (+0x44) is zero, and the record is 0x50 bytes.
#include <stdio.h>
#include <string.h>
#include <new>
#include "../src/compiled/00/c1/CPKVoiceParams_CPKVoiceParams_00c10a30.cpp"

static int g_overrideCtors, g_positionCtors;
static const void* g_overrideAt;
static const void* g_positionAt;
CSoundPlayParameterOverride::CSoundPlayParameterOverride() { ++g_overrideCtors; g_overrideAt = this; }
CSoundPosition::CSoundPosition() { ++g_positionCtors; g_positionAt = this; }

int main(void)
{
    static double storage[0x50 / sizeof(double) + 1];
    unsigned char* raw = (unsigned char*)storage;
    memset(raw, 0xEE, sizeof storage);
    CPKVoiceParams* p = new (raw) CPKVoiceParams;
    int ok = sizeof(CPKVoiceParams) == 0x50
        && g_overrideCtors == 1 && g_overrideAt == raw && g_positionCtors == 1 && g_positionAt == raw + 0x30
        && p->EmitterId == 0 && p->UserData == 0 && p->Gain == 1.0f && p->Pitch == 1.0f && p->Is3D == 0
        && p->Pan == 0.0f && p->WhichCallbacks == 0 && p->Unrecovered48 == 0 && p->Unrecovered4c == 0
        && raw[0x46] == 0xEE && raw[0x47] == 0xEE;
    printf(ok ? "00c10a30_TEST PASS\n" : "00c10a30_TEST FAIL\n");
    return ok ? 0 : 1;
}
