// Behaviour test of 0x00655230, CDefPointer<const CMeleeCombatAbilityDef>::Reset, run on the row's own object.
// Expected from the code of Fable.exe: the held definition loses one reference; at zero its slot 1 runs (Delete), while the pointer still stands. Then the pointer takes the new object,
// whose count stays as it is. Without a held definition only the pointer changes.
#include <cstdio>
#include <malloc.h>
struct Def { void** Table; unsigned long Count; unsigned long Tail; };
static Def g_a, g_b; static Def* g_pointers[3]; static int g_deleted, g_fails; static bool g_bad;
static void __fastcall Wrong(Def*) { g_bad = true; }
static void __fastcall Delete(Def* d) { ++g_deleted; if (d != &g_a || d->Count != 0 || g_pointers[1] != &g_a) g_bad = true; }
static void* g_table[4] = { (void*)Wrong, (void*)Delete, (void*)Wrong, (void*)Wrong };
extern "C" void __fastcall Function(Def** pointer, int, Def* object);
#pragma comment(linker, "/alternatename:@Function@12=?Reset@?$CDefPointer@$$CBVCMeleeCombatAbilityDef@@@@QAEXPBVCMeleeCombatAbilityDef@@@Z")
static void Run(const char* what, Def* old, unsigned long count, Def* next, unsigned long left, int deleted)
{
    g_a.Table = g_b.Table = g_table; g_a.Count = count; g_b.Count = 7; g_a.Tail = g_b.Tail = 0x5A; g_pointers[0] = g_pointers[2] = &g_b; g_pointers[1] = old; g_deleted = 0; g_bad = false;
    char* level = (char*)_alloca(16); Function(&g_pointers[1], 0, next); if (level - (char*)_alloca(16) != 16) g_bad = true;
    if (g_bad || g_deleted != deleted || g_pointers[1] != next || g_a.Count != left || g_b.Count != 7 || g_pointers[0] != &g_b || g_pointers[2] != &g_b || g_a.Table != g_table || g_a.Tail != 0x5A) { ++g_fails; printf("%s: count %lu, deleted %d\n", what, g_a.Count, g_deleted); }
}
int main()
{
    Run("held by others too", &g_a, 3, &g_b, 2, 0); Run("the last reference", &g_a, 1, &g_b, 0, 1); Run("nothing held", 0, 3, &g_b, 3, 0); Run("nothing new", &g_a, 2, 0, 1, 0); Run("the last, nothing new", &g_a, 1, 0, 0, 1);
    Run("neither", 0, 3, 0, 3, 0); Run("the same object", &g_a, 2, &g_a, 1, 0); Run("the same object, the last reference", &g_a, 1, &g_a, 0, 1); Run("count below zero", &g_a, 0, &g_b, 0xFFFFFFFF, 0);
    printf(g_fails ? "00655230_TEST FAIL\n" : "00655230_TEST PASS\n"); return g_fails ? 1 : 0;
}
