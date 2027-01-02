"""tests.py : tests of C_HELPERNAME_1 on the row's own object: the 13 deleting destructors of CIntelligentPointer<T> and the two DeleteData rows"""
from src import IP,SB,LEAF,cat
TOP='''#include <cstdio>
#include <cstring>
#include <malloc.h>
static int g_fails;
static void Fail(int line) { if (++g_fails < 20) printf("line %d\\n", line); }
#define CHECK(x) do { if (!(x)) Fail(__LINE__); } while (0)
'''
def al(dec,name): return '#pragma comment(linker, "/alternatename:%s=%s")\n'%(dec,name)
def END(a): return '''    printf(g_fails ? "%s_TEST FAIL\\n" : "%s_TEST PASS\\n"); return g_fails ? 1 : 0;
}
'''%(a,a)
def ip(a):
    n=LEAF[a]; assert n.startswith('??_G') and n.endswith('@@UAEPAXI@Z'); t='??_7'+n[4:-len('@@UAEPAXI@Z')]+'@@6B@'; mod=cat(a,'Module')
    return '''// Behaviour test of 0x%s, %s::`scalar deleting destructor'(unsigned int), run on the row's own object.
// Expected from the code of Fable.exe: ~CBaseIntelligentPointer runs once on the pointer, and no class table is stored before it; then the memory goes back when bit 0 of the flag is set. The pointer is
// returned. The function is slot 0 of the class table.
'''%(a.upper(),mod)+TOP+'''struct Pointer { void* const* Table; void* Data; };
extern "C" void* __fastcall Destroy(Pointer* self, int, unsigned int flag);
'''+al('@Destroy@12',n)+'''extern "C" void* const PointerTable[1];
'''+al('_PointerTable',t)+'''static Pointer g_memory[3]; static Pointer* const g_pointer = g_memory + 1; static int g_undone, g_deleted; static void* const g_other[1] = { 0 };
extern "C" void __fastcall StubGone(Pointer* self) { CHECK(self == g_pointer && self->Table == g_other && !g_deleted); ++g_undone; self->Table = 0; }
'''+al('??1CBaseIntelligentPointer@@UAE@XZ','@StubGone@4')+'''extern "C" Pointer* __fastcall StubMade(Pointer* self) { Fail(__LINE__); return self; }
'''+al('??0CBaseIntelligentPointer@@QAE@XZ','@StubMade@4')+'''void __cdecl operator delete(void* p) { CHECK(p == g_pointer && g_undone == 1); ++g_deleted; }
int main()
{
    typedef void* (__fastcall* Slot0)(Pointer* self, int, unsigned int flag);
    for (unsigned int flag = 0; flag < 16; ++flag) {
        memset(g_memory, 0x5A, sizeof g_memory); g_pointer->Table = g_other; g_undone = g_deleted = 0; Slot0 destroy = flag & 8 ? (Slot0)PointerTable[0] : Destroy;
        char* level = (char*)_alloca(16); void* got = destroy(g_pointer, 0, flag & 7); CHECK(level - (char*)_alloca(16) == 16);
        CHECK(got == g_pointer && g_undone == 1 && g_deleted == (int)(flag & 1)); CHECK(g_pointer->Table == 0 && g_pointer->Data == (void*)0x5A5A5A5A);
        for (int i = 0; i < 6; i += 4) CHECK(((long*)g_memory)[i] == 0x5A5A5A5A && ((long*)g_memory)[i + 1] == 0x5A5A5A5A);
    }
'''+END(a)
def sb(a):
    c={'00444d90':'CStatBar','00444dd0':'CCrimeStatBar'}[a]; E='CChangeText@CStatBar@NPlayerGui@@'
    return '''// Behaviour test of 0x%s, CCountedPointer<NPlayerGui::%s>::DeleteData(void*), run on the row's own object.
// Expected from the code of Fable.exe: nothing for 0. Else the list of changed texts at +0x64 is cleared, its node is freed if there is one, ~CStatBase runs on the bar, and the bar goes back; in this order.
'''%(a.upper(),c)+TOP+'''extern "C" void __fastcall DeleteData(void* data);
'''+al('@DeleteData@4',LEAF[a])+'''static long g_memory[64]; static long* const g_bar = g_memory + 4; static long g_node[4]; static char g_log[20]; static bool g_on, g_drop;
static void Log(char c) { int n = strlen(g_log); if (n < 18) { g_log[n] = c; g_log[n + 1] = 0; } }
extern "C" void __fastcall Clear(long* list) { CHECK(list == g_bar + 0x64 / 4); Log('c'); if (g_drop) *list = 0; }   // the node is read after the call
'''+al('?clear@?$_List_base@V'+E+'V?$allocator@V'+E+'@std@@@std@@QAEXXZ','@Clear@4')+'''extern "C" void __fastcall BaseGone(long* bar) { CHECK(bar == g_bar); Log('~'); }
'''+al('??1CStatBase@NPlayerGui@@QAE@XZ','@BaseGone@4')+'''extern "C" void __cdecl free(void* p) { if (g_on) { CHECK(p == g_node); Log('n'); } }
void __cdecl operator delete(void* p) { CHECK(p == g_bar); Log('d'); }
static void Run(const char* log, void* data, long* node, bool drop)
{
    int i; for (i = 0; i < 64; ++i) g_memory[i] = 0x5A000000 + i; g_bar[0x64 / 4] = (long)node; g_log[0] = 0; g_drop = drop; g_on = true;
    char* level = (char*)_alloca(16); DeleteData(data); int moved = level - (char*)_alloca(16); g_on = false; CHECK(moved == 16 && !strcmp(g_log, log));
    for (i = 0; i < 64; ++i) CHECK(g_memory[i] == (i == 4 + 0x64 / 4 ? (drop ? 0 : (long)node) : 0x5A000000 + i));
}
int main()
{
    Run("", 0, g_node, false); Run("cn~d", g_bar, g_node, false); Run("c~d", g_bar, 0, false); Run("c~d", g_bar, g_node, true);
'''+END(a)
def tests(): return {**{a:ip(a) for a in IP},**{a:sb(a) for a in SB}}
