// Behaviour test for 0x00820C90, CMap::ApplyAllScriptedMapBrushes. It links the row's object.
// Every brush of the list, from the first to the last, is applied by its own name and with its creation time (the flag is true). GetName and ApplyScriptedMapBrush are stubs that write down what they get.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@ApplyAll@4=?ApplyAllScriptedMapBrushes@CMap@@QAEXXZ")
#pragma comment(linker, "/alternatename:?GetName@CScriptedMapBrush@@QBEABVCCharString@@XZ=@GetName@4")
#pragma comment(linker, "/alternatename:?ApplyScriptedMapBrush@CMap@@QAEXABVCCharString@@_N@Z=@Apply@16")

extern "C" void __fastcall ApplyAll(void* map);

struct Node { Node* Next; Node* Prev; char Brush; char Name; };
static Node g_head, g_nodes[4]; static unsigned long g_map[8]; static char g_log[40]; static int g_n; static bool g_bad;
extern "C" const char* __fastcall GetName(const char* brush) { return brush + 1; }
extern "C" void __fastcall Apply(void* map, int, const char* name, int use_script_time) { if (map != g_map) g_bad = true; if (g_n < 38) { g_log[g_n++] = *name; g_log[g_n++] = (use_script_time & 255) == 1 ? '1' : '0'; } g_log[g_n] = 0; }

static void Run(int count, const char* log)
{
    int i; Node* last = &g_head; for (i = 0; i < count; ++i) { Node* n = &g_nodes[i]; n->Name = (char)('A' + i); last->Next = n; n->Prev = last; last = n; }
    last->Next = &g_head; g_head.Prev = last; g_map[3] = (unsigned long)&g_head; g_n = 0; g_log[0] = 0; ApplyAll(g_map);
    if (std::strcmp(g_log, log)) { std::printf("%d brushes: %s, expected %s\n", count, g_log, log); g_bad = true; }
}

int main()
{
    g_head.Name = '-'; Run(3, "A1B1C1"); Run(1, "A1"); Run(0, "");
    if (g_bad) { std::printf("00820c90_TEST FAIL\n"); return 1; }
    std::printf("00820c90_TEST PASS\n"); return 0;
}
