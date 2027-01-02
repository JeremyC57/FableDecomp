// Behaviour test of 0x00CBEEB0, ResetGlobalScriptDef, run on the row's own object.
// Expected from the code of Fable.exe: the definition held by the global pointer loses one reference; at zero its slot 1 runs (Delete), while the pointer still stands. Then the pointer is 0.
// Without a definition nothing happens.
#include <cstdio>
#include <malloc.h>
struct Def { void** Table; unsigned long Count; unsigned long Tail; };
static Def g_def; extern "C" Def* g_pointers[3]; Def* g_pointers[3]; static int g_deleted, g_fails; static bool g_bad;
#pragma comment(linker, "/alternatename:?pGlobalScriptDef@@3V?$CDefPointer@$$CBVCScriptDef@@@@A=_g_pointers")
static void __fastcall Wrong(Def*) { g_bad = true; }
static void __fastcall Delete(Def* d) { ++g_deleted; if (d != &g_def || d->Count != 0 || g_pointers[0] != &g_def) g_bad = true; }
static void* g_table[4] = { (void*)Wrong, (void*)Delete, (void*)Wrong, (void*)Wrong };
extern "C" void __fastcall Function(int, int);   // the two registers hold something else than the definition
#pragma comment(linker, "/alternatename:@Function@8=?ResetGlobalScriptDef@@YIXXZ")
static void Run(const char* what, Def* held, unsigned long count, unsigned long left, int deleted)
{
    g_def.Table = g_table; g_def.Count = count; g_def.Tail = 0x5A; g_pointers[0] = held; g_pointers[1] = g_pointers[2] = &g_def; g_deleted = 0; g_bad = false;
    char* level = (char*)_alloca(16); Function(77, 77); if (level - (char*)_alloca(16) != 16) g_bad = true;
    if (g_bad || g_deleted != deleted || g_pointers[0] != 0 || g_pointers[1] != &g_def || g_def.Count != left || g_def.Tail != 0x5A || g_def.Table != g_table) { ++g_fails; printf("%s: count %lu, deleted %d\n", what, g_def.Count, g_deleted); }
}
int main()
{
    Run("held by others too", &g_def, 3, 2, 0); Run("the last reference", &g_def, 1, 0, 1); Run("nothing held", 0, 3, 3, 0); Run("count below zero", &g_def, 0, 0xFFFFFFFF, 0);
    printf(g_fails ? "00cbeeb0_TEST FAIL\n" : "00cbeeb0_TEST PASS\n"); return g_fails ? 1 : 0;
}
