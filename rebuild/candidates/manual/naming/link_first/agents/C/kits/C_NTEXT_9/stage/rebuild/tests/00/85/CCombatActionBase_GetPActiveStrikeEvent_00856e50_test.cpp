// Takes in the source of the row, whose class stands in the unnamed namespace of that file: CCombatActionBase::GetPActiveStrikeEvent: std::for_each over the strike events of the action with a fresh finder, whose event is the answer.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include "../src/compiled/00/85/CCombatActionBase_GetPActiveStrikeEvent_00856e50.cpp"
static unsigned long g_self[0x100 / 4], g_node[2], g_event[4]; static int g_calls, g_wrong;
template<class I, class F> F __fastcall std::for_each(I first, I last, F finder)
{
    ++g_calls; if (*(void**)&first != (void*)g_event || *(void**)&last != (void*)g_node) ++g_wrong;
    if (finder.Frame != 77 || finder.PStrikeEvent != 0 || finder.FirstFinishFrame != 1000000) ++g_wrong;
    finder.PStrikeEvent = (CCombatActionBase::CStrikeEvent*)&g_event[2]; finder.Frame = 1; finder.FirstFinishFrame = 2; return finder;
}
class CLook : public CCombatActionBase { public: CStrikeEvent* Ask() { return GetPActiveStrikeEvent(); } };
#define CHECK(x) if (!(x)) { std::printf("00856e50_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    g_self[0x1c / 4] = 77; g_self[0xbc / 4] = (unsigned long)g_node; g_node[0] = (unsigned long)g_event; g_node[1] = (unsigned long)&g_event[1];
    CHECK((void*)((CLook*)g_self)->Ask() == (void*)&g_event[2] && g_calls == 1 && g_wrong == 0)
    std::printf("00856e50_TEST PASS\n");
    return 0;
}
