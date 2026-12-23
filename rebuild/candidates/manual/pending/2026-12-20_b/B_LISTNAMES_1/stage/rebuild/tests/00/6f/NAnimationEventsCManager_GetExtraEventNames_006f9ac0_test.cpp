// Behaviour test for 0x006F9AC0: the row's GetExtraEventNames hands the events of a known animation, the caller's list and the manager's symbols to for_each; nothing for an unknown one.
#define private public
#include "../src/compiled/00/6f/NAnimationEventsCManager_GetExtraEventNames_006f9ac0.cpp"
#include <stdio.h>
#include <string.h>

static int g_calls; static const void *g_first, *g_last, *g_names, *g_symbols;
namespace std {
template<class Iterator, class Function> Function FABLE_FASTCALL for_each(Iterator first, Iterator last, Function f)
{
    ++g_calls; g_first = first; g_last = last; g_names = f.EventNames; g_symbols = f.EventSymbolMap; return f;
}
}

int main()
{
    static double room[64]; static int list[3]; static double events[8];
    NAnimationEvents::CManager& m = *(NAnimationEvents::CManager*)room; std::vector<CCharString>& names = *(std::vector<CCharString>*)list;
    struct { unsigned long anim; void* start; long size; } map[2] = { { 3, 0, 0 }, { 8, events, 2 } };
    void** v = (void**)&m.AnimToExtraEventsMap; v[0] = map; v[1] = map + 2; v[2] = map + 2;
    m.GetExtraEventNames(8, names);
    bool ok = g_calls == 1 && g_first == events && g_last == (const NAnimationEvents::CEvent*)events + 2 && g_names == &names && g_symbols == &m.EventSymbolMap;
    m.GetExtraEventNames(5, names); m.GetExtraEventNames(9, names);
    ok = ok && g_calls == 1;
    m.GetExtraEventNames(3, names);                                            // known, but without events: an empty range
    ok = ok && g_calls == 2 && g_first == 0 && g_last == 0;
    printf(ok ? "006f9ac0_TEST PASS\n" : "006f9ac0_TEST FAIL %d\n", g_calls);
    return ok ? 0 : 1;
}
