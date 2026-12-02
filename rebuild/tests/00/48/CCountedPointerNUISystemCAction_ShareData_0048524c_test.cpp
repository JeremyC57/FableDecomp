// Behaviour test for 0x0048524C (wfr3 C02): links the row object's
// ?ShareData@?$CCountedPointer@VCMenuEntry@NUISystem@@@@QAEXPAVCMenuEntry@NUISystem@@PAVCCPPointerInfo@@@Z. The shared engine/CCountedPointer.h
// with ShareData and ReleaseData declared only (FABLE_RETAIL_CCOUNTEDPOINTER_SHAREDATA_DECL_ONLY / _RELEASEDATA_DECL_ONLY): the row defines
// ShareData, the test defines the out-of-line release (the masked callee 0x004850F9) as a probe. T stays incomplete.
#include <cstdio>
#define FABLE_RETAIL_CCOUNTEDPOINTER_SHAREDATA_DECL_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
namespace NUISystem { class CMenuEntry; }
typedef CCountedPointer<NUISystem::CMenuEntry> TPointer;
static int g_releases = 0;
static void* g_dataAtRelease = 0;
static CCPPointerInfo* g_infoAtRelease = 0;
template<> void TPointer::ReleaseData()
{
    ++g_releases; g_dataAtRelease = Data; g_infoAtRelease = Info;
}
int main()
{
    static int objA, objB, objC;
    NUISystem::CMenuEntry* a = reinterpret_cast<NUISystem::CMenuEntry*>(&objA);
    NUISystem::CMenuEntry* b = reinterpret_cast<NUISystem::CMenuEntry*>(&objB);
    NUISystem::CMenuEntry* c = reinterpret_cast<NUISystem::CMenuEntry*>(&objC);
    static char buf[sizeof(TPointer)];
    TPointer* p = reinterpret_cast<TPointer*>(buf);
    static CCPPointerInfo first(3, 0, 0), second(7, 0, 0);
    p->Data = a; p->Info = &first;
    p->ShareData(c, &first);                       // same block: nothing changes
    if (g_releases != 0 || p->Data != a || p->Info != &first || first.RefCount != 3) { std::printf("FAIL 1\n"); return 1; }
    p->ShareData(b, &second);                      // release the old, install both, acquire one reference
    if (g_releases != 1 || g_dataAtRelease != (void*)a || g_infoAtRelease != &first || p->Data != b || p->Info != &second
        || second.RefCount != 8) { std::printf("FAIL 2\n"); return 2; }
    p->ShareData(c, 0);                            // null block: release, install, no acquire
    if (g_releases != 2 || g_dataAtRelease != (void*)b || p->Data != c || p->Info != 0 || second.RefCount != 8) { std::printf("FAIL 3\n"); return 3; }
    std::printf("FRONTEND_0048524c_TEST PASS\n");
    return 0;
}
