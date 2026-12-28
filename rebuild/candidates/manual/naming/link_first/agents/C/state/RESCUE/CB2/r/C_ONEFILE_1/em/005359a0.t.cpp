// Behaviour test for 0x005359A0, the deleting destructor of std::list<CCountedPointer<NUISystem::CAction> >. It links the row's object.
// The list is cleared, then its head node freed, if it has one, then the list itself, but only when bit 0 of the flags is set; the function gives the list back.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@DeletingDestructor@12=??_G?$list@V?$CCountedPointer@VCAction@NUISystem@@@@V?$allocator@V?$CCountedPointer@VCAction@NUISystem@@@@@std@@@std@@QAEPAXI@Z")
#pragma comment(linker, "/alternatename:?clear@?$_List_base@V?$CCountedPointer@VCAction@NUISystem@@@@V?$allocator@V?$CCountedPointer@VCAction@NUISystem@@@@@std@@@std@@QAEXXZ=@Clear@4")

extern "C" void* __fastcall DeletingDestructor(void* list, int, unsigned int flags);

static long g_node[3]; static void* g_list; static bool g_bad; static char g_log[20]; static int g_n;
static void Log(char c) { if (g_n < 19) g_log[g_n++] = c; g_log[g_n] = 0; }
extern "C" void __fastcall Clear(void* list) { Log(list == &g_list ? 'c' : '?'); }
extern "C" void __cdecl free(void* block) { if (block == g_node) Log('n'); else if (block == &g_list) Log('?'); }     // the C library frees blocks of its own, those have no letter
void __cdecl operator delete(void* block) { if (block == &g_list) Log('d'); else if (block) Log('?'); }

static void Run(void* node, unsigned int flags, const char* expected)
{
    g_list = node; g_n = 0; g_log[0] = 0; void* result = DeletingDestructor(&g_list, 0, flags);
    if (result != &g_list || std::strcmp(g_log, expected)) { std::printf("flags %u: %s, expected %s\n", flags, g_log, expected); g_bad = true; }
}

int main()
{
    Run(g_node, 1, "cnd"); Run(g_node, 0, "cn"); Run(0, 1, "cd"); Run(0, 0, "c"); Run(g_node, 2, "cn"); Run(g_node, 3, "cnd");
    if (g_bad) { std::printf("005359a0_TEST FAIL\n"); return 1; }
    std::printf("005359a0_TEST PASS\n"); return 0;
}
