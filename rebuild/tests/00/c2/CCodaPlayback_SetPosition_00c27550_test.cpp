// Leaf: ?SetPosition@CCodaPlayback@@UAEXABVC3DVector@@@Z
// Flags: /EHsc
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_C3DVECTOR_SWAPYZ
#include "engine/CodaPositionApi.h"
#include "engine/C3DVector.h"
#include "libpk/CCodaPlayback.h"
#include "libpk/PKCProtectionInstance.h"


#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
struct CPanel {};
static int depth, enters, leaves, swaps, calls;
static CHANDLE handle;
static C3DVector expected;
PKCCriticalSection::PKCCriticalSection() {}
PKCCriticalSection::~PKCCriticalSection() {}
PKCCriticalSection g_soundLock;
PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* section) : m_pSection(section), m_tick(0) {
    assert(section == &g_soundLock && depth == 0); ++depth; ++enters;
}
PKCProtectionInstance::~PKCProtectionInstance() {
    assert(depth == 1 && m_pSection == &g_soundLock); --depth; ++leaves;
}
C3DVector C3DVector::SwapYZ() const {
    assert(depth == 1 && expected.X == X && expected.Y == Y && expected.Z == Z);
    C3DVector result(X,Z,Y); ++swaps; return result;
}
extern "C" void FABLE_STDCALL CODA_3DSourceSetPosition(CHANDLE h, const CVECTOR* v) {
    assert(h == handle && depth == 1);
    assert(v->x == expected.X && v->y == expected.Z && v->z == expected.Y);
    ++calls;
}
void CCodaPlayback::SetSourceProperty20(float) { abort(); }
void CCodaPlayback::SetVolume(CPanel*,float) { abort(); }
void CCodaPlayback::v02() { abort(); }
void CCodaPlayback::v03() { abort(); }
void CCodaPlayback::v04() { abort(); }
void CCodaPlayback::v05() { abort(); }
void CCodaPlayback::SetSourcePropertyFC(float) { abort(); }
int main() {
    CCodaPlayback playback;
    int handles[2];
    int total = 0, submissions = 0;
    for (int enabled = 0; enabled < 2; ++enabled) {
        for (int n=-64; n<=64; ++n) {
            handle = &handles[(n+64)%2]; playback.m_pSource=handle;
            playback.m_b3D = enabled != 0;
            expected = C3DVector(n*0.5f,n*n-2.0f,-n*1.25f);
            playback.SetPosition(expected); ++total; submissions += enabled;
            assert(enters == total && leaves == total && depth == 0);
            assert(swaps == submissions && calls == submissions);
        }
    }
    puts("00c27550_TEST PASS"); return 0;
}
