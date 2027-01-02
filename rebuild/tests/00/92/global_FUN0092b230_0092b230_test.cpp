// Behaviour test of 0x0092B230, the constructor of list<CThingGameObject*>::const_iterator, run on the row's own object.
// Expected from the code of Fable.exe: The node goes into the iterator, also a null pointer; the iterator is returned. The node is not touched.
#include <cstdio>
#include <cstring>
#include <setjmp.h>
struct Node { Node* Next; Node* Previous; void* Value; };
static jmp_buf g_before, g_after;
static bool Kept() { return !memcmp(g_before, g_after, 20); }   // ebp, ebx, edi, esi and esp of the caller
static Node g_nodes[5]; static int g_fails;   // 0 is the head of the list; the nodes are not in the order of their addresses
static void Make(int count) { static const int order[5] = { 0, 3, 1, 4, 2 }; for (int i = 0; i <= count; ++i) { Node* n = &g_nodes[order[i]]; n->Next = &g_nodes[order[(i + 1) % (count + 1)]]; n->Previous = &g_nodes[order[(i + count) % (count + 1)]]; n->Value = n; } }
static void Check(bool good, const char* what, int run) { if (!good) { ++g_fails; printf("%s, run %d\n", what, run); } }
extern "C" void* __fastcall Function(Node** self, int, Node* node);
#pragma comment(linker, "/alternatename:@Function@12=??0?$_List_iterator@PAVCThingGameObject@@U?$_Const_traits@PAVCThingGameObject@@@std@@@std@@QAE@PAU?$_List_node@PAVCThingGameObject@@@1@@Z")
int main()
{
    for (int run = 0; run < 2; ++run) {
        Make(4); Node saved[5]; memcpy(saved, g_nodes, sizeof saved); Node* words[3] = { &g_nodes[1], &g_nodes[2], &g_nodes[3] }; Node* node = run ? 0 : &g_nodes[4];
        setjmp(g_before); void* result = Function(&words[1], 0, node); setjmp(g_after); Check(Kept(), "registers", run);
        Check(result == &words[1] && words[1] == node && words[0] == &g_nodes[1] && words[2] == &g_nodes[3] && !memcmp(saved, g_nodes, sizeof saved), "iterator", run);
    }
    printf(g_fails ? "0092b230_TEST FAIL\n" : "0092b230_TEST PASS\n"); return g_fails ? 1 : 0;
}
