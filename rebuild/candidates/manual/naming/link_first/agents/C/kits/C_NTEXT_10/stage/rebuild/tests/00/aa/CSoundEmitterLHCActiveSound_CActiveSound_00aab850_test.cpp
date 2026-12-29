// Behaviour test for 0x00AAB850 the constructor of CSoundEmitterLH::CActiveSound, linked with the row object.
#include <cstdio>
#include <cstring>
#include <new>
class CBaseClassNonCopyable { protected: CBaseClassNonCopyable(); virtual ~CBaseClassNonCopyable(); };
static int g_base = 0; CBaseClassNonCopyable::CBaseClassNonCopyable() { ++g_base; } CBaseClassNonCopyable::~CBaseClassNonCopyable() { }   // stubs
class CCharString { public: void* P; CCharString(); ~CCharString(); };
CCharString::CCharString() : P((void*)0x1234) { } CCharString::~CCharString() { }
class CASoundBank;
class CSoundEmitterLH { public: class CActiveSound { public: void* Table; long Word[8]; CActiveSound(long sampleID, CASoundBank& bank, long sample, float startTime, bool is3D, bool headRelative); }; };   // the row

int main()
{
    static unsigned char raw[48]; int bank; const long* q = (const long*)raw; memset(raw, 0xaa, sizeof(raw));
    new (raw) CSoundEmitterLH::CActiveSound(11, *(CASoundBank*)&bank, 33, 1.5f, true, false);
    bool ok = g_base == 1 && q[0] != 0 && q[0] != (long)0xaaaaaaaa && q[1] == 0 && q[2] == 11 && q[3] == (long)&bank && *(const float*)&q[4] == 1.5f && raw[0x14] == 1 && raw[0x15] == 0
        && raw[0x16] == 0xaa && q[6] == 33 && q[7] == 0x1234 && q[8] == 0 && raw[0x24] == 0xaa;
    new (raw) CSoundEmitterLH::CActiveSound(-1, *(CASoundBank*)&bank, 0, 0.0f, false, true);
    ok &= q[2] == -1 && raw[0x14] == 0 && raw[0x15] == 1 && q[6] == 0;
    std::printf(ok ? "00aab850_TEST PASS\n" : "00aab850_TEST FAIL\n");
    return ok ? 0 : 1;
}
