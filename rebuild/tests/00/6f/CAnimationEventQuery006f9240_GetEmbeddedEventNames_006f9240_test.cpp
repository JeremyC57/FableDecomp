// Behaviour test for 0x006F9240: the row's GetEmbeddedEventNames looks the animation up, passes the caller's list to its stats and gives its share of them back.
#define private public
#include "../src/compiled/00/6f/CAnimationEventQuery006f9240_GetEmbeddedEventNames_006f9240.cpp"
#include <stdio.h>
#include <string.h>

static unsigned long g_index; static const void* g_bank; static const void* g_stats; static const void* g_names; static int g_deleted; static CCPPointerInfo* g_info; static int g_room[4], g_anim[4];
static void __fastcall Gone(void*) { ++g_deleted; }
const C3DAnimationInfo* CMeshDataBank::PeekAnimation(unsigned long index) const { g_bank = this; g_index = index; return (const C3DAnimationInfo*)g_anim; }
CCountedPointer<const C3DAnimationStats> C3DAnimationInfo::GetAnimationStats() const
{
    CCountedPointer<const C3DAnimationStats> p; void** w = (void**)&p;
    w[0] = this == (const C3DAnimationInfo*)g_anim ? g_room : 0; w[1] = g_info; ++g_info->RefCount;
    return p;
}
void C3DAnimationStats::GetAllEventNames(std::vector<CCharString>& names) const { g_stats = this; g_names = &names; }

int main()
{
    static double room[64]; static int list[3]; static int bank[4];
    NAnimationEvents::CManager& m = *(NAnimationEvents::CManager*)room; std::vector<CCharString>& names = *(std::vector<CCharString>*)list;
    m.MeshDataBank = (const CMeshDataBank*)bank; g_info = new CCPPointerInfo(1, Gone, g_room);
    m.GetEmbeddedEventNames(5, names);
    bool ok = g_index == 5 && g_bank == bank && g_stats == g_room && g_names == &names && g_info->RefCount == 1 && g_deleted == 0;
    g_info->RefCount = 0; g_names = 0; m.GetEmbeddedEventNames(6, names);      // the row holds the last share now
    ok = ok && g_index == 6 && g_names == &names && g_deleted == 1;
    printf(ok ? "006f9240_TEST PASS\n" : "006f9240_TEST FAIL %d\n", g_deleted);
    return ok ? 0 : 1;
}
