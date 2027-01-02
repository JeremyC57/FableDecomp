// Behaviour test of 0x0092B270, std::__distance of two list<CThingGameObject*>::const_iterator, run on the row's own object.
// Expected from the code of Fable.exe: The number of steps from the first iterator to the last; 0 when they are the same node. Iterators and nodes stay. The tag is not read.
#include <cstdio>
#include <cstring>
#include <setjmp.h>
struct Node { Node* Next; Node* Previous; void* Value; };
static jmp_buf g_before, g_after;
static bool Kept() { return !memcmp(g_before, g_after, 20); }   // ebp, ebx, edi, esi and esp of the caller
static Node g_nodes[5]; static int g_fails;   // 0 is the head of the list; the nodes are not in the order of their addresses
static void Make(int count) { static const int order[5] = { 0, 3, 1, 4, 2 }; for (int i = 0; i <= count; ++i) { Node* n = &g_nodes[order[i]]; n->Next = &g_nodes[order[(i + 1) % (count + 1)]]; n->Previous = &g_nodes[order[(i + count) % (count + 1)]]; n->Value = n; } }
static void Check(bool good, const char* what, int run) { if (!good) { ++g_fails; printf("%s, run %d\n", what, run); } }
extern "C" int __cdecl Function(Node* const* first, Node* const* last, const void* tag);
#pragma comment(linker, "/alternatename:_Function=??$__distance@U?$_List_iterator@PAVCThingGameObject@@U?$_Const_traits@PAVCThingGameObject@@@std@@@std@@@std@@YAHABU?$_List_iterator@PAVCThingGameObject@@U?$_Const_traits@PAVCThingGameObject@@@std@@@0@0ABUinput_iterator_tag@0@@Z")
int main()
{
    for (int run = 0; run < 25; ++run) {
        Make(4); Node saved[5]; memcpy(saved, g_nodes, sizeof saved); Node* first = &g_nodes[run % 5]; Node* last = &g_nodes[run / 5]; Node* was[2] = { first, last }; int steps = 0; for (Node* n = first; n != last; n = n->Next) ++steps;
        setjmp(g_before); int result = Function(&first, &last, (void*)1); setjmp(g_after); Check(Kept(), "registers", run);
        Check(result == steps && first == was[0] && last == was[1] && !memcmp(saved, g_nodes, sizeof saved), "steps", run);
    }
    printf(g_fails ? "0092b270_TEST FAIL\n" : "0092b270_TEST PASS\n"); return g_fails ? 1 : 0;
}
