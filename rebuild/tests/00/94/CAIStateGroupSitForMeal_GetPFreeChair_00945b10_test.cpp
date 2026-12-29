// Takes in the source of the row, whose predicate stands in the unnamed namespace of that file: CAIStateGroup_SitForMeal::GetPFreeChair: the first seat with space among the things the creature's home owns, when it is an object, or none.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#define private public                                     // the function is private; the test calls it
#include "../src/compiled/00/94/CAIStateGroupSitForMeal_GetPFreeChair_00945b10.cpp"
#undef private
typedef std::list<CIntelligentPointer<CThing> >::const_iterator TIterator;
struct SNode { SNode* next; SNode* prev; unsigned long table; void* item; };
struct SEntry { long kind; void* component; };
static unsigned long g_self[0x48 / 4], g_brain[0x20 / 4], g_creature[0x1d8 / 4], g_home[0x120 / 4], g_owner[0x14 / 4], g_other[0x14 / 4], g_found[0x120 / 4];
static SEntry g_entries[4]; static SNode g_head, g_first, g_second, g_empty; static void* g_answer; static int g_calls, g_wrong, g_asked;
CBaseObject* CBaseIntelligentPointer::GetPItem() const { ++g_asked; return ((CBaseObject**)this)[1]; }
namespace std {
template<class I, class P> I __fastcall find_if(I first, I last, P predicate)
{
    ++g_calls; if (*(void**)&first != (void*)g_head.next || *(void**)&last != (void*)&g_head || (void*)predicate.POwner != (void*)g_home) ++g_wrong;
    *(void**)&first = g_answer; return first;
}
}
#define CHECK(x) if (!(x)) { std::printf("00945b10_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    g_self[1] = (unsigned long)g_brain; g_brain[0x18 / 4] = (unsigned long)g_creature; g_creature[0x16c / 4] = (unsigned long)g_home;
    g_head.next = &g_first; g_head.prev = &g_second; g_first.next = &g_second; g_first.prev = &g_head; g_second.next = &g_head; g_second.prev = &g_first;
    g_empty.next = &g_empty; g_empty.prev = &g_empty; g_owner[3] = (unsigned long)&g_head; g_other[3] = (unsigned long)&g_empty; g_second.item = g_found; g_head.item = g_owner;
    g_entries[0].kind = 0x20; g_entries[0].component = g_other; g_entries[1].kind = 0x21; g_entries[1].component = g_owner; g_entries[2].kind = 0x22; g_entries[2].component = g_other;
    g_home[17] = (unsigned long)g_entries; g_home[18] = (unsigned long)(g_entries + 3); g_home[19] = (unsigned long)(g_entries + 4); g_home[9] = 2;
    const CAIStateGroup_SitForMeal* self = (const CAIStateGroup_SitForMeal*)g_self;
    g_found[0x6c / 4] = 0x800; g_answer = &g_second; CHECK((void*)self->GetPFreeChair() == (void*)g_found && g_calls == 1 && g_asked == 2)          // the chair the search names
    g_found[0x6c / 4] = ~0x800UL; CHECK(self->GetPFreeChair() == 0 && g_calls == 2 && g_asked == 4) g_calls = 1; g_asked = 2;  // the thing found is no object
    g_found[0x6c / 4] = 0x800; g_answer = &g_head; CHECK(self->GetPFreeChair() == 0 && g_calls == 2 && g_asked == 3)                                // the end of the list: none
    g_entries[1].kind = 0x1f; g_entries[0].kind = 0x1e; g_entries[2].kind = 0x20; g_entries[3].kind = 0; g_entries[3].component = g_owner;
    g_answer = &g_second; CHECK((void*)self->GetPFreeChair() == (void*)g_found && g_calls == 3)                          // no entry of the kind: the end of the map is read
    g_home[9] = ~2UL; CHECK(self->GetPFreeChair() == 0 && g_calls == 3 && g_asked == 6)                                  // the home owns nothing
    g_home[9] = 2; g_creature[0x16c / 4] = 0; CHECK(self->GetPFreeChair() == 0 && g_calls == 3 && g_wrong == 0)          // no home
    std::printf("00945b10_TEST PASS\n");
    return 0;
}
