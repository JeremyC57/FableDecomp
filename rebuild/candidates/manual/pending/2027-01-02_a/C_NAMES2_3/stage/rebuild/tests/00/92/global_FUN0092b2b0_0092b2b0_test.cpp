// Behaviour test of 0x0092B2B0, list<CThingGameObject*>::size() const, run on the row's own object.
// Expected from the code of Fable.exe: The number of nodes without the head; 0 for an empty list. List and nodes stay.
#include <cstdio>
#include <cstring>
#include <setjmp.h>
struct Node { Node* Next; Node* Previous; void* Value; };
static jmp_buf g_before, g_after;
static bool Kept() { return !memcmp(g_before, g_after, 20); }   // ebp, ebx, edi, esi and esp of the caller
static Node g_nodes[5]; static int g_fails;   // 0 is the head of the list; the nodes are not in the order of their addresses
static void Make(int count) { static const int order[5] = { 0, 3, 1, 4, 2 }; for (int i = 0; i <= count; ++i) { Node* n = &g_nodes[order[i]]; n->Next = &g_nodes[order[(i + 1) % (count + 1)]]; n->Previous = &g_nodes[order[(i + count) % (count + 1)]]; n->Value = n; } }
static void Check(bool good, const char* what, int run) { if (!good) { ++g_fails; printf("%s, run %d\n", what, run); } }
extern "C" unsigned int __fastcall Function(Node** list);
#pragma comment(linker, "/alternatename:@Function@4=?size@?$list@PAVCThingGameObject@@V?$allocator@PAVCThingGameObject@@@std@@@std@@QBEIXZ")
int main()
{
    for (int run = 0; run < 5; ++run) {
        Make(run); Node saved[5]; memcpy(saved, g_nodes, sizeof saved); Node* list = &g_nodes[0];
        setjmp(g_before); unsigned int result = Function(&list); setjmp(g_after); Check(Kept(), "registers", run);
        Check(result == (unsigned int)run && list == &g_nodes[0] && !memcmp(saved, g_nodes, sizeof saved), "size", run);
    }
    printf(g_fails ? "0092b2b0_TEST FAIL\n" : "0092b2b0_TEST PASS\n"); return g_fails ? 1 : 0;
}
