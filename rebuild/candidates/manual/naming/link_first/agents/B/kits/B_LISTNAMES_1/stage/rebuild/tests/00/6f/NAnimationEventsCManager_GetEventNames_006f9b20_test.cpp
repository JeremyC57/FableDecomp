// Behaviour test for 0x006F9B20: the row's GetEventNames asks for the embedded names only when they are in use, then always for the extra ones.
#define private public
#include "../src/compiled/00/6f/NAnimationEventsCManager_GetEventNames_006f9b20.cpp"
#include <stdio.h>
#include <string.h>

static int g_log[8], g_n; static unsigned long g_anim; static const void* g_names;
void NAnimationEvents::CManager::GetEmbeddedEventNames(unsigned long anim, std::vector<CCharString>& names) const { g_log[g_n++] = 1; g_anim = anim; g_names = &names; }
void NAnimationEvents::CManager::GetExtraEventNames(unsigned long anim, std::vector<CCharString>& names) const { g_log[g_n++] = 2; g_anim = anim; g_names = &names; }

int main()
{
    static double room[64]; static int list[3];
    NAnimationEvents::CManager& m = *(NAnimationEvents::CManager*)room; std::vector<CCharString>& names = *(std::vector<CCharString>*)list;
    m.UseEmbeddedEvents = false; m.GetEventNames(7, names);
    bool ok = sizeof(m) <= sizeof(room) && g_n == 1 && g_log[0] == 2 && g_anim == 7 && g_names == &names;
    m.UseEmbeddedEvents = true; m.GetEventNames(9, names);
    ok = ok && g_n == 3 && g_log[1] == 1 && g_log[2] == 2 && g_anim == 9 && g_names == &names;
    printf(ok ? "006f9b20_TEST PASS\n" : "006f9b20_TEST FAIL %d\n", g_n);
    return ok ? 0 : 1;
}
