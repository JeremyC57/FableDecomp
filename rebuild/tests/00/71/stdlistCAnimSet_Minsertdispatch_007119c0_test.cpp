// Behaviour test for 0x007119C0: list<CAnimSet>::_M_insert_dispatch(position, first, last, tag)
// It links the row's own object. Expected from the code of Fable.exe: for each set of [first, last), in this order, a node of 5Ch bytes with a copy of the set, linked in before the position; an empty range does nothing.
#include <stdio.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; if (g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
static bool g_on; static int g_new, g_copy; static unsigned int g_size[16];
static int g_block[16][0x18]; static const void* g_from[16]; static void* g_to[16];
static double g_library[0x2000]; static unsigned int g_used;                               // the C library asks for memory of its own before and after the test
extern "C" void* __cdecl malloc(unsigned int size)
{
    if (!g_on) { void* p = g_library + g_used; g_used += (size + 7) / 8 + 1; CHECK(g_used < 0x2000); return p; }
    CHECK(g_new < 16 && size <= sizeof g_block[0]); g_size[g_new] = size; return g_block[g_new++];
}
// the copy constructor of CAnimSet: remembers both sets and copies the 54h bytes
extern "C" void* __fastcall Copy(void* to, int, const void* from) { CHECK(g_copy < 16); g_to[g_copy] = to; g_from[g_copy++] = from; memcpy(to, from, 0x54); return to; }
#pragma comment(linker, "/alternatename:??0CAnimSet@@QAE@ABV0@@Z=@Copy@12")
struct Node { Node* next; Node* prev; int set[0x15]; };
static Node g_source[5], g_target[4];
// a list of `count` elements in nodes[1..]; nodes[0] is the header
static void MakeList(Node* nodes, int count, int mark) { for (int i = 0; i <= count; ++i) { nodes[i].next = &nodes[i < count ? i + 1 : 0]; nodes[i].prev = &nodes[i ? i - 1 : count]; for (int j = 0; j < 0x15; ++j) nodes[i].set[j] = mark + 0x100 * i + j; } }
extern "C" void __cdecl Unused() { CHECK(false); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@PBG@Z=_Unused")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:??0CCompleteAnimation@CAnimateThing@@QAE@XZ=_Unused")
extern "C" void __cdecl free(void*) { CHECK(!g_on); }
void __cdecl operator delete(void*) { CHECK(!g_on); }
extern "C" void __fastcall Function(void* list, int, Node* position, Node* first, Node* last, const void* tag);
#pragma comment(linker, "/alternatename:@Function@24=??$_M_insert_dispatch@U?$_List_iterator@VCAnimSet@@U?$_Const_traits@VCAnimSet@@@std@@@std@@@?$list@VCAnimSet@@V?$allocator@VCAnimSet@@@std@@@std@@QAEXU?$_List_iterator@VCAnimSet@@U?$_Nonconst_traits@VCAnimSet@@@std@@@1@U?$_List_iterator@VCAnimSet@@U?$_Const_traits@VCAnimSet@@@std@@@1@1ABU__false_type@1@@Z")
int main()
{
    for (int have = 0; have <= 3; ++have) for (int place = 0; place <= have; ++place) for (int first = 1; first <= 5; ++first) for (int last = first; last <= 5; ++last)
    {
        MakeList(g_source, 4, 0x10000); MakeList(g_target, have, 0x20000); Node before[5]; memcpy(before, g_source, sizeof before);
        Node* position = &g_target[place]; Node* head = g_target; g_new = g_copy = 0; int count = last - first;
        g_on = true; Function(&head, 0, position, &g_source[first % 5], &g_source[last % 5], &g_fails); g_on = false;
        CHECK(head == g_target); CHECK(g_new == count && g_copy == count); CHECK(!memcmp(before, g_source, sizeof before));
        // walk the target: the elements before the position, the copies, the position and what follows
        Node* expect[16]; int n = 0; int stop = place ? place : have + 1;
        for (int i = 1; i < stop; ++i) expect[n++] = &g_target[i];
        for (int i = 0; i < count; ++i) { expect[n++] = (Node*)g_block[i]; CHECK(g_size[i] == 0x5C); CHECK(g_from[i] == g_source[first + i].set && g_to[i] == ((Node*)g_block[i])->set); CHECK(!memcmp(((Node*)g_block[i])->set, g_source[first + i].set, 0x54)); }
        for (int i = stop; i <= have; ++i) expect[n++] = &g_target[i];
        Node* at = g_target; for (int i = 0; i < n; ++i) { CHECK(at->next == expect[i] && expect[i]->prev == at); at = expect[i]; } CHECK(at->next == g_target && g_target[0].prev == at);
    }
    printf(g_fails ? "007119c0_TEST FAIL\n" : "007119c0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
