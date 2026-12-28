// Behaviour test for 0x005356A0, std::_List_base<CCountedPointer<NUISystem::CAction> >::clear. It links the row's object.
// Every node goes once, in the order of the list; the count of its object goes down by one; the last owner lets the object go and frees the count block. The head stays and points to itself.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Clear@4=?clear@?$_List_base@V?$CCountedPointer@VCAction@NUISystem@@@@V?$allocator@V?$CCountedPointer@VCAction@NUISystem@@@@@std@@@std@@QAEXXZ")

extern "C" void __fastcall Clear(void* list);

struct Node { Node* Next; Node* Prev; void* Object; void** Block; };
static Node g_head, g_nodes[4]; static void* g_blocks[3][3]; static int g_objects[3]; static bool g_bad; static char g_log[40]; static int g_n;
static void Check(bool good) { if (!good) g_bad = true; } static void Log(char c, int i) { if (g_n < 38) { g_log[g_n++] = c; g_log[g_n++] = (char)('0' + i); } g_log[g_n] = 0; }
void __cdecl operator delete(void* block) { for (int i = 0; i < 3; ++i) if (block == g_blocks[i]) { Log('b', i); return; } if (block) Log('b', 9); }
extern "C" void __cdecl free(void* node) { for (int i = 0; i < 4; ++i) if (node == &g_nodes[i]) { Log('n', i); Check(g_nodes[i].Object == 0 && g_nodes[i].Block == 0); g_nodes[i].Next = g_nodes[i].Prev = (Node*)1; return; } }   // the C library frees blocks of its own, those have no letter; a freed node is not read again
static void __fastcall LetGo(void* object) { for (int i = 0; i < 3; ++i) if (object == &g_objects[i]) { Log('o', i); Check(g_blocks[i][0] == 0); return; } Log('o', 9); }

static void Run(int count, const int* objects, const long* owners, const char* expected)       // node i holds objects[i] (-1: none); owners: the counts before
{
    int i; Node* last = &g_head; g_n = 0; g_log[0] = 0; void* list = &g_head;
    for (i = 0; i < 3; ++i) { g_blocks[i][0] = (void*)owners[i]; g_blocks[i][1] = (void*)&LetGo; g_blocks[i][2] = &g_objects[i]; }
    for (i = 0; i < count; ++i) { Node& n = g_nodes[i]; n.Object = objects[i] < 0 ? 0 : (void*)&g_objects[objects[i]]; n.Block = objects[i] < 0 ? 0 : g_blocks[objects[i]]; last->Next = &n; n.Prev = last; last = &n; }
    last->Next = &g_head; g_head.Prev = last; g_head.Object = g_head.Block = (void**)0x55;
    Clear(&list);
    if (std::strcmp(g_log, expected)) { std::printf("%s, expected %s\n", g_log, expected); g_bad = true; }
    Check(list == &g_head && g_head.Next == &g_head && g_head.Prev == &g_head && g_head.Object == (void*)0x55 && g_head.Block == (void**)0x55);
}

int main()
{
    static const int first[4] = { 0, 1, -1, 0 }, second[2] = { 2, 1 }; static const long owners[3] = { 2, 5, 1 }, two[3] = { 1, 1, 2 };
    Run(4, first, owners, "n0n1n2o0b0n3"); Check((long)g_blocks[1][0] == 4 && (long)g_blocks[2][0] == 1);
    Run(2, second, two, "n0o1b1n1"); Check((long)g_blocks[2][0] == 1);
    Run(0, first, owners, "");
    if (g_bad) { std::printf("005356a0_TEST FAIL\n"); return 1; }
    std::printf("005356a0_TEST PASS\n"); return 0;
}
