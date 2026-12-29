// Behaviour test for 0x00C27AF0 the constructor of CCodaPlayback: the table and three cleared words, linked with the row object.
#include <cstdio>
#include <cstring>
#include <new>
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#include "libpk/CCodaPlayback.h"
static int g_slot = -1;                                                       // the eight functions of the table are stubs with their slot number
void CCodaPlayback::SetSourceProperty20(float) { g_slot = 0; } void CCodaPlayback::SetVolume(CPanel*, float) { g_slot = 1; }
void CCodaPlayback::GetPlayProgress(CPanel*, SPlayProgress*) { g_slot = 2; } void CCodaPlayback::ResetLoopCount() { g_slot = 3; }
void CCodaPlayback::ResetPlayback() { g_slot = 4; } void CCodaPlayback::Finish() { g_slot = 5; }
void CCodaPlayback::SetSourcePropertyFC(float) { g_slot = 6; } void CCodaPlayback::SetPosition(const C3DVector&) { g_slot = 7; }
typedef void (__fastcall* TNone)(void* self);

int main()
{
    static unsigned long raw[24]; int i; memset(raw, 0xaa, sizeof(raw));
    CCodaPlayback* p = new (raw) CCodaPlayback; bool ok = (void*)p == raw && raw[0] != 0xaaaaaaaa && raw[1] == 0 && raw[2] == 0 && raw[3] == 0;
    for (i = 4; i < 24; ++i) ok &= raw[i] == 0xaaaaaaaa;
    TNone* table = (TNone*)raw[0]; for (i = 3; i < 6; ++i) { table[i](p); ok &= g_slot == i; }
    ((void (__fastcall*)(void*, int, const void*))table[7])(p, 0, 0); ok &= g_slot == 7;
    std::printf(ok ? "00c27af0_TEST PASS\n" : "00c27af0_TEST FAIL\n");
    return ok ? 0 : 1;
}
