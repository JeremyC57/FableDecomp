"""tests.py : tests of C_USEDCOPY_1, all on the row's own object; each also runs the copy that the kit cures"""
TOP='''#include <cstdio>
#include <cstring>
#include <malloc.h>
static int g_fails;
static void Fail(int line) { if (++g_fails < 20) printf("line %d\\n", line); }
#define CHECK(x) do { if (!(x)) Fail(__LINE__); } while (0)
'''
def END(a): return '''    printf(g_fails ? "%s_TEST FAIL\\n" : "%s_TEST PASS\\n"); return g_fails ? 1 : 0;
}
'''%(a,a)
def al(dec,name): return '#pragma comment(linker, "/alternatename:%s=%s")\n'%(dec,name)
X={}
X['0066ccc0']='''// Behaviour test of 0x0066CCC0, CRegionMinimap::CRegionMinimap(), run on the row's own object.
// Expected from the code of Fable.exe: the surface at +0x24 gets its class table and two zeros, the texture at +0x34 two zeros, the vectors at +0x48 and +0x58 three zeros each; nothing else is written,
// not even the third member of the surface (+0x30). Slot 0 of the class table (0x0041C9C0) puts the table back, calls CSurface::Uninitialise once and frees the surface when bit 0 of the flag is set.
'''+TOP+'''typedef unsigned long D;
extern "C" void* __fastcall Construct(D* minimap);
'''+al('@Construct@4','??0CRegionMinimap@@QAE@XZ')+'''extern "C" void* const SurfaceTable[1];
'''+al('_SurfaceTable','??_7CSurface@@6B@')+'''static D g_memory[41]; static D* const g_minimap = g_memory + 8; static int g_undone, g_deleted;   // 0x64 bytes between two guards
extern "C" void __fastcall StubUninitialise(D* surface) { CHECK(surface == g_minimap + 9 && surface[0] == (D)SurfaceTable && !g_deleted); ++g_undone; surface[1] = 0x33; }
'''+al('?Uninitialise@CSurface@@QAEXXZ','@StubUninitialise@4')+'''extern "C" void Never() { Fail(__LINE__); }   // ~CTexture is in the object, and nothing here calls it
'''+al('?Uninitialise@CTexture@@QAEXXZ','_Never')+'''void __cdecl operator delete(void* p) { CHECK(p == g_minimap + 9 && g_undone == 1); ++g_deleted; }
typedef void* (__fastcall* Slot0)(void* self, int, unsigned int flag);
int main()
{
    int i; static const int zero[] = { 10, 11, 13, 14, 18, 19, 20, 22, 23, 24 }; D want[41];
    for (i = 0; i < 41; ++i) want[i] = 0x5A000000 + i;
    memcpy(g_memory, want, sizeof want);
    want[8 + 9] = (D)SurfaceTable; for (i = 0; i < 10; ++i) want[8 + zero[i]] = 0;
    char* level = (char*)_alloca(16); void* made = Construct(g_minimap); CHECK(level - (char*)_alloca(16) == 16);
    CHECK(made == g_minimap); for (i = 0; i < 41; ++i) CHECK(g_memory[i] == want[i]); CHECK(!g_undone && !g_deleted);
    for (unsigned int flag = 0; flag < 8; ++flag) {
        Slot0 destroy = *(Slot0*)g_minimap[9]; g_minimap[9] = 0x1234; g_undone = g_deleted = 0; want[8 + 10] = 0x33;
        level = (char*)_alloca(16); made = destroy(g_minimap + 9, 0, flag); CHECK(level - (char*)_alloca(16) == 16);
        CHECK(made == g_minimap + 9 && g_undone == 1 && g_deleted == (int)(flag & 1)); for (i = 0; i < 41; ++i) CHECK(g_memory[i] == want[i]);
    }
'''+END('0066ccc0')
X['00a148d0']='''// Behaviour test of 0x00A148D0, CAsyncLoadingMemoryPool::CAsyncLoadingMemoryPool(), run on the row's own object.
// Expected from the code of Fable.exe: the base constructor runs on the object, then the class table is stored over the base's; nothing else is written, and the object is returned. Slot 0 of the table
// (0x00A14B40) puts the table back, runs the base destructor once and frees the object when bit 0 of the flag is set. Slots 1 to 3 are MoveResource, CanMoveResource and ValidateResource of the base.
'''+TOP+'''typedef unsigned long D;
extern "C" void* __fastcall Construct(D* pool);
'''+al('@Construct@4','??0CAsyncLoadingMemoryPool@@QAE@XZ')+'''extern "C" void* const PoolTable[4];
'''+al('_PoolTable','??_7CAsyncLoadingMemoryPool@@6B@')+'''static D g_pool[16]; static int g_based, g_undone, g_deleted;
extern "C" void* __fastcall StubBase(D* pool) { CHECK(pool == g_pool + 4); ++g_based; pool[0] = 0x77; pool[1] = 0x78; return 0; }
'''+al('??0CHandleBasedMemoryPool@@QAE@XZ','@StubBase@4')+'''extern "C" void __fastcall StubBaseGone(D* pool) { CHECK(pool == g_pool + 4 && pool[0] == (D)PoolTable && !g_deleted); ++g_undone; pool[0] = 0x79; }
'''+al('??1CHandleBasedMemoryPool@@UAE@XZ','@StubBaseGone@4')+'''extern "C" void __fastcall StubMove(void*, int, void*, long, void*, void*, unsigned long) { }
'''+al('?MoveResource@CHandleBasedMemoryPool@@MAEXPAXJ00K@Z','@StubMove@28')+'''extern "C" bool __fastcall StubCanMove(void*, int, void*, long) { return true; }
'''+al('?CanMoveResource@CHandleBasedMemoryPool@@MAE_NPAXJ@Z','@StubCanMove@16')+'''extern "C" void __fastcall StubValidate(void*, int, void*) { }
'''+al('?ValidateResource@CHandleBasedMemoryPool@@MAEXPAX@Z','@StubValidate@12')+'''void __cdecl operator delete(void* p) { CHECK(p == g_pool + 4 && g_undone == 1); ++g_deleted; }
typedef void* (__fastcall* Slot0)(void* self, int, unsigned int flag);
int main()
{
    int i; D want[16]; for (i = 0; i < 16; ++i) g_pool[i] = want[i] = 0x5A000000 + i;
    want[4] = (D)PoolTable; want[5] = 0x78;
    char* level = (char*)_alloca(16); void* made = Construct(g_pool + 4); CHECK(level - (char*)_alloca(16) == 16);
    CHECK(made == g_pool + 4 && g_based == 1 && !g_undone && !g_deleted); for (i = 0; i < 16; ++i) CHECK(g_pool[i] == want[i]);
    CHECK(PoolTable[1] == (void*)StubMove && PoolTable[2] == (void*)StubCanMove && PoolTable[3] == (void*)StubValidate);
    for (unsigned int flag = 0; flag < 8; ++flag) {
        Slot0 destroy = (Slot0)PoolTable[0]; g_pool[4] = 0x1234; g_undone = g_deleted = 0; want[4] = 0x79;
        level = (char*)_alloca(16); made = destroy(g_pool + 4, 0, flag); CHECK(level - (char*)_alloca(16) == 16);
        CHECK(made == g_pool + 4 && g_based == 1 && g_undone == 1 && g_deleted == (int)(flag & 1)); for (i = 0; i < 16; ++i) CHECK(g_pool[i] == want[i]);
    }
'''+END('00a148d0')
NV=lambda n: al(n,'_Never')
X['00df5c90']='''// Behaviour test of 0x00DF5C90, CQ_TraderConflictEvilScript::CQ_TraderConflictEvilScript(CScriptDataBase*, CGameScriptInterfaceBase&), run on the row's own object.
// Expected from the code of Fable.exe: CScriptBase's constructor first; then the game at +0x40, the data at +0x44, the class table, an empty vector at +0x48 and last a timer of pDSTGame (slot 87,
// RegisterTimer) at +0x6C. Slot 0 of the table (0x00DFA080) undoes the timer, the vector and the base in this order and frees the script when bit 0 of the flag is set; slots 1 to 4 are RegisterMain,
// Main and Init of the class and OnPersist of CScriptBase.
'''+TOP+'''typedef unsigned long D;
extern "C" void* __fastcall Construct(D* script, int, void* data, void* game);
'''+al('@Construct@16','??0CQ_TraderConflictEvilScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z')+'''extern "C" void* const ScriptTable[5];
'''+al('_ScriptTable','??_7CQ_TraderConflictEvilScript@NScript@@6B@')+'''static D g_memory[44]; static D* const g_script = g_memory + 8; static char g_log[40];
static void Log(char c) { int n = strlen(g_log); if (n < 38) { g_log[n] = c; g_log[n + 1] = 0; } }
static void* g_gameTable[88]; static struct Game { void** Table; } g_game = { g_gameTable };
extern "C" Game* DstGame; Game* DstGame = &g_game;
'''+al('?pDSTGame@@3PAVCGameScriptInterfaceBase@@A','_DstGame')+'''static long __fastcall RegisterTimer(Game* game) { CHECK(game == &g_game && g_script[18] == 0 && g_script[27] == 0x5A00001B + 8); Log('r'); return 4711; }
extern "C" void* __fastcall StubBase(D* script) { CHECK(script == g_script && script[16] == 0x5A000018); Log('b'); script[0] = 0x77; script[1] = 0x78; return 0; }
'''+al('??0CScriptBase@@QAE@XZ','@StubBase@4')+'''extern "C" void __fastcall StubTimerGone(D* timer) { CHECK(timer == g_script + 27); Log('t'); }
'''+al('??1CTimer@@QAE@XZ','@StubTimerGone@4')+'''extern "C" void __fastcall StubVectorGone(D* vector) { CHECK(vector == g_script + 18); Log('v'); }
'''+al('??1?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@QAE@XZ','@StubVectorGone@4')+'''extern "C" void __fastcall StubBaseGone(D* script) { CHECK(script == g_script); Log('B'); }
'''+al('??1CScriptBase@@UAE@XZ','@StubBaseGone@4')+'''void __cdecl operator delete(void* p) { CHECK(p == g_script); Log('d'); }
extern "C" void StubRegisterMain() { } extern "C" void StubMain() { Log('m'); } extern "C" void StubInit() { Log('i'); } extern "C" void StubPersist() { Log('p'); }
'''+al('?RegisterMain@CQ_TraderConflictEvilScript@NScript@@UAEXXZ','_StubRegisterMain')+al('?Main@CQ_TraderConflictEvilScript@NScript@@UAEXXZ','_StubMain')+al('?Init@CQ_TraderConflictEvilScript@NScript@@UAEXXZ','_StubInit')+al('?OnPersist@CScriptBase@@UAEXAAVCPersistContext@@@Z','_StubPersist')+'''extern "C" void Never() { Fail(__LINE__); }
'''+NV('?Init@CScriptBase@@MAEXXZ')+NV('?Main@CScriptBase@@MAEXXZ')+NV('?RegisterMain@CScriptBase@@MAEXXZ')+'''typedef void* (__fastcall* Slot0)(void* self, int, unsigned int flag);
int main()
{
    int i; D want[44]; int data = 0, game = 0; g_gameTable[87] = (void*)RegisterTimer;
    for (i = 0; i < 44; ++i) want[i] = 0x5A000000 + i;
    memcpy(g_memory, want, sizeof want); want[8] = (D)ScriptTable; want[9] = 0x78; want[8 + 16] = (D)&game; want[8 + 17] = (D)&data; want[8 + 18] = want[8 + 19] = want[8 + 20] = 0; want[8 + 27] = 4711;
    char* level = (char*)_alloca(16); void* made = Construct(g_script, 0, &data, &game); CHECK(level - (char*)_alloca(16) == 16);
    CHECK(made == g_script && !strcmp(g_log, "br")); for (i = 0; i < 44; ++i) CHECK(g_memory[i] == want[i]);
    CHECK(ScriptTable[1] == (void*)StubRegisterMain && ScriptTable[2] == (void*)StubMain && ScriptTable[3] == (void*)StubInit && ScriptTable[4] == (void*)StubPersist);
    for (unsigned int flag = 0; flag < 8; ++flag) {
        g_log[0] = 0; level = (char*)_alloca(16); made = ((Slot0)ScriptTable[0])(g_script, 0, flag); CHECK(level - (char*)_alloca(16) == 16);
        CHECK(made == g_script && !strcmp(g_log, flag & 1 ? "tvBd" : "tvB")); for (i = 0; i < 44; ++i) CHECK(g_memory[i] == want[i]);
    }
'''+END('00df5c90')
A=X['00df5c90']; i=A.index('int main()'); A=A[:i]; j=A.index('#include <cstdio>')
def one(t,a,b): assert t.count(a)==1,(t.count(a),a); return t.replace(a,b)
A=one(A[j:],'extern "C" void* __fastcall Construct(D* script, int, void* data, void* game);','extern "C" void* __fastcall Alloc(void* data, void* game);'); A=one(A,al('@Construct@16','??0CQ_TraderConflictEvilScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z'),al('@Alloc@8','?Alloc@CQ_TraderConflictEvilScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z'))
A=one(A,'typedef void* (__fastcall* Slot0)(void* self, int, unsigned int flag);\n','static bool g_none;\nvoid* __cdecl operator new(unsigned int size) { CHECK(size == 0x70); Log('+"'n'"+'); return g_none ? 0 : g_script; }\n')
X['00dfa020']='''// Behaviour test of 0x00DFA020, CQ_TraderConflictEvilScript::Alloc(CScriptDataBase*, CGameScriptInterfaceBase&), run on the object of its unit 0x00DF5C90.
// Expected from the code of Fable.exe: new(0x70); without memory 0 and nothing else. Else CScriptBase's constructor, the game at +0x40, the data at +0x44, the class table, an empty vector at +0x48 and a timer
// of pDSTGame (slot 87, RegisterTimer) at +0x6C; the other members are not written. The script is returned.
'''+A+'''int main()
{
    int i; D want[44]; int data = 0, game = 0; g_gameTable[87] = (void*)RegisterTimer; for (i = 0; i < 44; ++i) want[i] = 0x5A000000 + i;
    memcpy(g_memory, want, sizeof want); g_none = true;
    char* level = (char*)_alloca(16); void* made = Alloc(&data, &game); CHECK(level - (char*)_alloca(16) == 16); CHECK(!made && !strcmp(g_log, "n")); for (i = 0; i < 44; ++i) CHECK(g_memory[i] == want[i]);
    want[8] = (D)ScriptTable; want[9] = 0x78; want[8 + 16] = (D)&game; want[8 + 17] = (D)&data; want[8 + 18] = want[8 + 19] = want[8 + 20] = 0; want[8 + 27] = 4711; g_none = false; g_log[0] = 0;
    level = (char*)_alloca(16); made = Alloc(&data, &game); CHECK(level - (char*)_alloca(16) == 16); CHECK(made == g_script && !strcmp(g_log, "nbr")); for (i = 0; i < 44; ++i) CHECK(g_memory[i] == want[i]);
'''+END('00dfa020')
X['00436fb0']='''// Behaviour test of 0x00436FB0, CTBaseSingleton<CEngineManager>::Get(), run on the row's own object.
// Expected from the code of Fable.exe: when PClass has its object, that one is returned and nothing else happens. Else new(0x14), the class table, a list node of malloc(0xC) that points to itself twice,
// three zeros for the vector, and CCountedPointer::Reset: an old count block loses one reference (at zero its function runs on its data and the block is freed), a new block of 12 bytes gets count 1, the
// destroy function and the object. Without memory for the object there is no block and the pointer stays 0. The destroy function deletes the object through slot 0 of its class table (0x00437020), which
// calls ~CEngineManager and frees the object when bit 0 of the flag is set.
'''+TOP+'''typedef unsigned long D;
struct Counted { D* Data; D* Info; };
extern "C" D* __fastcall Get();
'''+al('@Get@0','?Get@?$CTBaseSingleton@VCEngineManager@@@@SIAAVCEngineManager@@XZ')+'''extern "C" void* const ManagerTable[1];
'''+al('_ManagerTable','??_7CEngineManager@@6B@')+'''extern "C" Counted ThePointer; Counted ThePointer;
'''+al('?PClass@?$CTBaseSingleton@VCEngineManager@@@@0V?$CCountedPointer@VCEngineManager@@@@A','_ThePointer')+'''static char g_log[60]; static D g_object[7], g_info[5], g_node[5], g_old[3]; static bool g_noObject, g_noInfo; static int g_on;
static void Log(char c) { int n = strlen(g_log); if (n < 58) { g_log[n] = c; g_log[n + 1] = 0; } }
void* __cdecl operator new(unsigned int size)
{
    if (size == 0x14) { Log('O'); return g_noObject ? 0 : g_object + 1; }
    CHECK(size == 0xC && ThePointer.Data == (g_noObject ? 0 : g_object + 1)); Log('I'); return g_noInfo ? 0 : g_info + 1;
}
void __cdecl operator delete(void* p) { Log(p == g_object + 1 ? 'o' : p == g_old ? 'x' : '?'); }
extern "C" void* __cdecl malloc(unsigned int size) { static char own[60000]; static unsigned int at; if (g_on) { CHECK(size == 0xC); Log('N'); return g_node + 1; } void* p = own + at; at += (size + 15) & ~15u; return at < sizeof own ? p : 0; }
extern "C" void __cdecl free(void*) { if (g_on) Log('?'); }
extern "C" void __fastcall StubGone(D* manager) { CHECK(manager == g_object + 1); Log('~'); }
'''+al('??1CEngineManager@@UAE@XZ','@StubGone@4')+'''static void __fastcall OldGone(void* data) { CHECK(data == (void*)0x4321 && g_old[0] == 0); Log('z'); }
typedef void* (__fastcall* Slot0)(void* self, int, unsigned int flag);
typedef void (__fastcall* Destroy)(void* data);
static void Run(const char* log, D* data, D* info)
{
    int i; for (i = 0; i < 7; ++i) g_object[i] = 0x5A000000 + i; for (i = 0; i < 5; ++i) { g_info[i] = 0x5B000000 + i; g_node[i] = 0x5C000000 + i; }
    ThePointer.Data = data; ThePointer.Info = info; g_log[0] = 0; g_on = 1;
    char* level = (char*)_alloca(16); D* got = Get(); int moved = level - (char*)_alloca(16); g_on = 0;
    CHECK(moved == 16); CHECK(!strcmp(g_log, log)); CHECK(got == ThePointer.Data); if (strcmp(g_log, log)) printf("%s instead of %s\\n", g_log, log);
    if (data) { CHECK(got == data && ThePointer.Info == info); return; }
    CHECK(got == (g_noObject ? 0 : g_object + 1)); CHECK(ThePointer.Info == (g_noObject || g_noInfo ? 0 : g_info + 1));
    if (!g_noObject) {
        CHECK(g_object[1] == (D)ManagerTable && g_object[2] == (D)(g_node + 1) && !g_object[3] && !g_object[4] && !g_object[5] && g_object[0] == 0x5A000000 && g_object[6] == 0x5A000006);
        CHECK(g_node[1] == (D)(g_node + 1) && g_node[2] == (D)(g_node + 1) && g_node[0] == 0x5C000000 && g_node[3] == 0x5C000003 && g_node[4] == 0x5C000004);
    }
    if (ThePointer.Info) CHECK(g_info[1] == 1 && g_info[3] == (D)(g_object + 1) && g_info[0] == 0x5B000000 && g_info[4] == 0x5B000004);
}
int main()
{
    D there = 1, block[3]; int i;
    block[0] = 1; block[1] = 0; block[2] = 0; Run("", &there, block); CHECK(block[0] == 1); Run("", &there, 0);
    g_noInfo = true; Run("ONI", 0, 0); g_noInfo = false; g_noObject = true; Run("O", 0, 0);
    g_old[0] = 2; g_old[1] = (D)OldGone; g_old[2] = 0x4321; Run("O", 0, g_old); CHECK(g_old[0] == 1); Run("Ozx", 0, g_old); g_noObject = false;
    g_old[0] = 3; Run("ONI", 0, g_old); CHECK(g_old[0] == 2); g_old[0] = 1; Run("ONzxI", 0, g_old);
    Run("ONI", 0, 0); Destroy destroy = (Destroy)g_info[2]; CHECK(destroy != 0);
    g_log[0] = 0; destroy(0); CHECK(!g_log[0]); destroy(g_object + 1); CHECK(!strcmp(g_log, "~o"));
    for (i = 0; i < 8; ++i) { g_log[0] = 0; char* level = (char*)_alloca(16); void* p = ((Slot0)ManagerTable[0])(g_object + 1, 0, i); CHECK(level - (char*)_alloca(16) == 16); CHECK(p == g_object + 1 && !strcmp(g_log, i & 1 ? "~o" : "~")); }
'''+END('00436fb0')
X['004f932c']='''// Behaviour test of 0x004F932C, std::vector<CAttackHistoryCombo>::operator=(const vector&), run on the row's own object.
// Expected from the code of Fable.exe: the same vector changes nothing. More elements than the block holds: a new block with the copies first, then the old elements and block go. Not more than there are:
// the copies are assigned and the rest is destroyed, each through 0x004E1CFC, which frees the element's own block if it has one. In between: assign up to the old size, copy-construct the others.
// The finish is set each time, the block stays as large as it was. An element is a vector of pairs (12 bytes) and a float; 0x004E1CFC also frees the element itself when bit 0 of its flag is set.
'''+TOP+'''class CAttackHistoryCombo { public: long* First; long* Last; long* End; long Multiplier; }; typedef CAttackHistoryCombo Combo;   // pairs of 8 bytes
namespace std {   // the two callees that are templates are written under their own names here
struct __false_type { }; template <class T> class allocator { };
template <class From, class To> To __fastcall __copy_ptrs(From first, From last, To result, const __false_type&);
template <class T, class A> class vector { protected: template <class From> T* _M_allocate_and_copy(unsigned int count, From first, From last); };
}
struct Combos { Combo* First; Combo* Last; Combo* End; };
extern "C" Combos* __fastcall Assign(Combos* self, int, const Combos* other);
'''+al('@Assign@12','??4?$vector@VCAttackHistoryCombo@@V?$allocator@VCAttackHistoryCombo@@@std@@@std@@QAEAAV01@ABV01@@Z')+'''extern "C" Combo* __fastcall DeleteCombo(Combo* self, int, unsigned int flag);
'''+al('@DeleteCombo@12','??_GCAttackHistoryCombo@@QAEPAXI@Z')+'''static char g_heap[60000]; static unsigned int g_top; static int g_live; static char g_log[60]; static bool g_on;
static void Log(char c) { int n = strlen(g_log); if (n < 58) { g_log[n] = c; g_log[n + 1] = 0; } }
static void* Take(unsigned int size) { char* p = g_heap + g_top + 8; g_top += size + 16; CHECK(g_top < sizeof g_heap); *(long*)(p - 8) = 0x600D; memset(p, 0x5B, size + 8); ++g_live; return p; }
static void Give(void* p) { CHECK(p && ((long*)p)[-2] == 0x600D); if (p) ((long*)p)[-2] = 0; --g_live; }
extern "C" void __cdecl free(void* p) { if (g_on) { Log('F'); Give(p); } }
void __cdecl operator delete(void* p) { Log('D'); Give(p); }
static void Clone(Combo* to, const Combo* from) { int n = from->Last - from->First; to->First = n ? (long*)Take(n * 4) : 0; memcpy(to->First, from->First, n * 4); to->Last = to->End = to->First + n; }
static void Drop(Combo* combo) { if (combo->First) Give(combo->First); }
extern "C" void __fastcall CopyPairs(Combo* self, int, const Combo* other) { CHECK(self->First == (long*)0x5B5B5B5B); Log('c'); Clone(self, other); }
'''+al('??0?$vector@U?$pair@W4EAttackHistoryType@@W4EDamageAttribute@@@std@@V?$allocator@U?$pair@W4EAttackHistoryType@@W4EDamageAttribute@@@std@@@2@@std@@QAE@ABV01@@Z','@CopyPairs@12')+'''template <> Combo* __fastcall std::__copy_ptrs<Combo*, Combo*>(Combo* first, Combo* last, Combo* result, const __false_type&) { Log('P'); for (; first != last; ++first, ++result) { Drop(result); Clone(result, first); result->Multiplier = first->Multiplier; } return result; }
static Combos* g_self; static int g_had;
extern "C" void __fastcall Clear(Combos* self) { CHECK(self == g_self && self->Last - self->First == g_had); Log('C'); for (Combo* p = self->First; p != self->Last; ++p) Drop(p); if (self->First) Give(self->First); self->First = self->Last = self->End = (Combo*)0x1230; }
'''+al('?_M_clear@?$vector@VCAttackHistoryCombo@@V?$allocator@VCAttackHistoryCombo@@@std@@@std@@IAEXXZ','@Clear@4')+'''template <class T, class A> template <class From> T* std::vector<T, A>::_M_allocate_and_copy(unsigned int count, From first, From last)
{
    CHECK((void*)this == (void*)g_self && count == (unsigned int)(last - first)); Log('A'); Combo* made = (Combo*)Take(count * sizeof(Combo)); for (Combo* p = made; first != last; ++first, ++p) { Clone(p, first); p->Multiplier = first->Multiplier; } return made;
}
template Combo* std::vector<Combo, std::allocator<Combo> >::_M_allocate_and_copy<const Combo*>(unsigned int, const Combo*, const Combo*);
static unsigned int g_seed = 7;
static int Any(int n) { g_seed = g_seed * 1103515245 + 12345; return (int)((g_seed >> 16) & 0x7FFF) % n; }
static int Blocks(const Combos* v) { int n = v->First ? 1 : 0; for (Combo* p = v->First; p != v->Last; ++p) n += p->First != 0; return n; }
static void Make(Combos* v, int size, int room)
{
    v->First = room ? (Combo*)Take(room * sizeof(Combo)) : 0; v->Last = v->First + size; v->End = v->First + room;
    for (int i = 0; i < size; ++i) { long steps[8]; Combo from; int n = Any(4) * 2, k; for (k = 0; k < n; ++k) steps[k] = Any(1000); from.First = steps; from.Last = steps + n; Clone(&v->First[i], &from); v->First[i].Multiplier = Any(1000); }
}
static void Run(int size, int room, int others, bool same)
{
    Combos pair[3]; memset(pair, 0x5A, sizeof pair); Combos* self = &pair[1]; Combos other; int i; char want[60]; int n = 0;
    g_top = 0; g_live = 0; Make(self, size, room); Make(&other, others, others + Any(2)); Combos before = other, was = *self; Combo* block = self->First;
    if (!same) {
        if (others > room) { want[n++] = 'A'; want[n++] = 'C'; } else { want[n++] = 'P'; for (i = others; i < size; ++i) if (self->First[i].First) want[n++] = 'F'; for (i = size; i < others; ++i) want[n++] = 'c'; }
    }
    want[n] = 0; g_self = self; g_had = size; g_log[0] = 0; g_on = true;
    char* level = (char*)_alloca(16); Combos* got = Assign(self, 0, same ? self : &other); int moved = level - (char*)_alloca(16); g_on = false;
    CHECK(moved == 16 && got == self); CHECK(!strcmp(g_log, want)); CHECK(!memcmp(&other, &before, sizeof other)); for (i = 0; i < 3; ++i) CHECK(((long*)&pair[0])[i] == 0x5A5A5A5A && ((long*)&pair[2])[i] == 0x5A5A5A5A);
    if (same) { CHECK(!memcmp(&was, self, sizeof was) && g_live == Blocks(self) + Blocks(&other)); return; }
    CHECK(self->Last - self->First == others && self->End - self->First == (others > room ? others : room) && (others > room || self->First == block)); CHECK(g_live == Blocks(self) + Blocks(&other));
    for (i = 0; i < others; ++i) { Combo* a = &self->First[i]; Combo* b = &other.First[i]; int k = b->Last - b->First; CHECK(a->Last - a->First == k && (!k || a->First != b->First) && !memcmp(a->First, b->First, k * 4) && a->Multiplier == b->Multiplier); }
}
int main()
{
    for (int size = 0; size < 5; ++size) for (int room = size; room < 7; ++room) for (int others = 0; others < 8; ++others) { Run(size, room, others, false); Run(size, room, others, true); }
    for (unsigned int flag = 0; flag < 8; ++flag) for (int full = 0; full < 2; ++full) {
        g_top = 0; g_live = 0; g_log[0] = 0; Combo* combo = (Combo*)Take(sizeof(Combo)); long steps[2] = { 1, 2 }; Combo from; from.First = steps; from.Last = steps + 2 * full; Clone(combo, &from);
        g_on = true; char* level = (char*)_alloca(16); Combo* got = DeleteCombo(combo, 0, flag); int moved = level - (char*)_alloca(16); g_on = false;
        CHECK(moved == 16 && got == combo); CHECK(!strcmp(g_log, full ? (flag & 1 ? "FD" : "F") : (flag & 1 ? "D" : ""))); CHECK(g_live == (flag & 1 ? 0 : 1));
    }
'''+END('004f932c')
M='?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@std@@'
X['0053cef6']='''// Behaviour test of 0x0053CEF6, std::vector<std::map<unsigned long, NUISystem::CUIState> >::_M_insert_overflow(position, x, const __false_type&, fill_len, atend), run on the row's own object.
// Expected from the code of Fable.exe: a new block for size + max(size, fill_len) maps of 12 bytes; into it, in this order, a copy of each map before the position, fill_len copies of x and, unless atend,
// a copy of each map from the position on, all by the copy constructor of map (0x0053CB9B), which is never called for address 0. Then _M_clear on the old contents, and the three pointers of the new block.
'''+TOP+'''struct Map { long Header; long Count; long Compare; };
struct Maps { Map* First; Map* Last; Map* End; };
extern "C" void __fastcall InsertOverflow(Maps* self, int, Map* position, const Map* x, const void* tag, unsigned int count, bool atend);
'''+al('@InsertOverflow@28','?_M_insert_overflow@?$vector@V'+M+'V?$allocator@V'+M+'@2@@std@@IAEXPAV'+M[:-5]+'@2@ABV32@ABU__false_type@2@I_N@Z')+'''static Map g_old[8], g_new[24]; static Maps g_vectors[3]; static Maps* const g_self = &g_vectors[1]; static int g_made, g_allocated, g_cleared; static unsigned int g_wanted; static bool g_none; static Maps g_was;
extern "C" void __fastcall CopyMap(Map* self, int, const Map* other) { CHECK(self && self >= g_new && self < g_new + 24 && self->Compare == 0x5B5B5B5B && !g_cleared); self->Header = other->Header; self->Count = other->Count; self->Compare = ++g_made; }
'''+al('??0'+M+'QAE@ABV01@@Z','@CopyMap@12')+'''extern "C" Map* __fastcall Allocate(Map** self, int, unsigned int count, const void* hint) { CHECK(self == &g_self->End && !hint && !g_made && !g_cleared); g_wanted = count; ++g_allocated; return g_none ? 0 : g_new + 1; }
'''+al('ALLOC','@Allocate@16')+'''extern "C" void __fastcall Clear(Maps* self) { CHECK(self == g_self && !memcmp(self, &g_was, sizeof g_was)); ++g_cleared; self->First = self->Last = self->End = (Map*)0x1230; }
'''+al('CLEAR','@Clear@4')+'''static void Run(int size, int at, int count, bool atend)
{
    int i; for (i = 0; i < 8; ++i) { g_old[i].Header = 100 + i; g_old[i].Count = 200 + i; g_old[i].Compare = 0; } memset(g_new, 0x5B, sizeof g_new); memset(g_vectors, 0x5A, sizeof g_vectors);
    Map x = { 7, 8, 9 }; Map* block = g_none ? 0 : g_new + 1; g_self->First = g_none ? 0 : g_old; g_self->Last = g_self->First + size; g_self->End = g_self->First + size + 1; g_was = *g_self; g_made = g_allocated = g_cleared = 0; int total = size + (size > count ? size : count);
    char tag = 0; char* level = (char*)_alloca(16); InsertOverflow(g_self, 0, g_self->First + at, &x, &tag, count, atend); CHECK(level - (char*)_alloca(16) == 16);
    int filled = at + count + (atend ? 0 : size - at); CHECK(g_allocated == 1 && g_cleared == 1 && g_wanted == (unsigned int)total && g_made == (g_none ? 0 : filled));
    CHECK(g_self->First == block && g_self->Last == block + filled && g_self->End == block + total); for (i = 0; i < 3; ++i) CHECK(((long*)&g_vectors[0])[i] == 0x5A5A5A5A && ((long*)&g_vectors[2])[i] == 0x5A5A5A5A);
    if (!g_none) for (i = -1; i < 20; ++i) { long want = i < 0 || i >= filled ? 0x5B5B5B5B : i < at ? 100 + i : i < at + count ? 7 : 100 + i - count; CHECK(g_new[1 + i].Header == want && g_new[1 + i].Count == (want == 7 ? 8 : want == 0x5B5B5B5B ? want : want + 100) && (want == 0x5B5B5B5B || g_new[1 + i].Compare == i + 1)); }
}
int main()
{
    for (int size = 0; size < 6; ++size) for (int at = 0; at <= size; ++at) for (int count = 0; count < 8; ++count) { Run(size, at, count, false); Run(size, at, count, true); }
    g_none = true; Run(0, 0, 1, false); Run(0, 0, 1, true);   // no memory: nothing is built at address 0
'''+END('0053cef6')
X['007d2260']='''// Behaviour test of 0x007D2260, std::vector<CShoveHaPennyRegionDef>::erase(first, last), run on the row's own object.
// Expected from the code of Fable.exe: the elements from last on are assigned down to first on, one after the other; then the elements behind them are destroyed, each through slot 0 of its class table with flag 0,
// then the finish is set and first is returned. An assignment takes +0x04 to +0x23, the three lowest bits of +0x24, +0x28 and +0x2C; the class table, the other bits of +0x24 and the bytes +0x25 to +0x27 stay.
'''+TOP+'''struct Region { void** Table; long Words[8]; unsigned char Bits; unsigned char Pad[3]; long Start; long Score; };   // 0x30 bytes
struct Regions { Region* First; Region* Last; Region* End; };
extern "C" Region* __fastcall Erase(Regions* self, int, Region* first, Region* last);
'''+al('@Erase@16','ERASE')+'''static Region g_regions[18]; static Region g_want[18]; static Regions g_vectors[3]; static Regions* const g_self = &g_vectors[1]; static Region* g_next; static Region* g_last;
static void* __fastcall Destroy(Region* self, int, unsigned int flag) { CHECK(flag == 0 && self == g_next && g_self->Last == g_last); CHECK(!memcmp(g_regions, g_want, sizeof g_want)); ++g_next; return 0; }
static void* g_tables[18][1]; static unsigned int g_seed = 5;
static unsigned char Any() { g_seed = g_seed * 1103515245 + 12345; return (unsigned char)(g_seed >> 16); }
static void Run(int size, int first, int last)
{
    int i; for (i = 0; i < (int)sizeof g_regions; ++i) ((unsigned char*)g_regions)[i] = Any(); for (i = 0; i < 18; ++i) { g_tables[i][0] = (void*)Destroy; g_regions[i].Table = g_tables[i]; }
    memcpy(g_want, g_regions, sizeof g_want); Region* block = g_regions + 1; int left = size - (last - first);
    for (i = 0; i < size - last; ++i) { Region* to = g_want + 1 + first + i; Region* from = g_want + 1 + last + i; memcpy(to->Words, from->Words, 32); to->Bits = (to->Bits & 0xF8) | (from->Bits & 7); to->Start = from->Start; to->Score = from->Score; }
    memset(g_vectors, 0x5A, sizeof g_vectors); g_self->First = block; g_self->Last = g_last = block + size; g_self->End = block + 16; g_next = block + left;
    char* level = (char*)_alloca(16); Region* got = Erase(g_self, 0, block + first, block + last); CHECK(level - (char*)_alloca(16) == 16);
    CHECK(got == block + first && g_next == block + size && g_self->First == block && g_self->Last == block + left && g_self->End == block + 16); CHECK(!memcmp(g_regions, g_want, sizeof g_want));
    for (i = 0; i < 3; ++i) CHECK(((long*)&g_vectors[0])[i] == 0x5A5A5A5A && ((long*)&g_vectors[2])[i] == 0x5A5A5A5A);
}
int main()
{
    for (int size = 0; size <= 14; ++size) for (int first = 0; first <= size; ++first) for (int last = first; last <= size; ++last) Run(size, first, last);
'''+END('007d2260')
X['00b67ec0']='''// Behaviour test of 0x00B67EC0, CEngineLandscapeRenderer::AddFrameForegroundTexturesUsed(const unsigned short* textures, long count, float priority), run on the row's own object.
// Expected from the code of Fable.exe: a priority below 0 counts as 0. For each texture: a number beyond the priorities (+0x698) makes them number + 1 long with -1.0f, and the flags (+0x6A4) as long with 0
// (longer flags are cut). A texture whose priority is below 0 goes to the end of the used list (+0x68C) and takes the priority; else the lower priority stays. A full list gets a block for twice its size, one
// at least, and only then is the old block freed; there is never a malloc(0) or a free(0).
'''+TOP+'''struct Words { long* First; long* Last; long* End; }; struct Floats { float* First; float* Last; float* End; }; struct Bytes { unsigned char* First; unsigned char* Last; unsigned char* End; };
struct Renderer { unsigned char Before[0x68C]; Words Used; Floats Priorities; Bytes Flags; unsigned char After[16]; };
extern "C" void __fastcall AddTextures(Renderer* self, int, const unsigned short* textures, long count, float priority);
'''+al('@AddTextures@20','?AddFrameForegroundTexturesUsed@CEngineLandscapeRenderer@@QAEXPBGJM@Z')+'''static Renderer g_renderer; static char g_heap[6000000]; static unsigned int g_top; static bool g_on; static int g_live, g_mallocs, g_frees, g_firsts; static unsigned int g_size;
static void* Take(unsigned int size) { char* p = g_heap + g_top + 8; g_top += (size + 23) & ~7u; if (g_top > sizeof g_heap) { Fail(__LINE__); g_top = 0; p = g_heap + 8; } *(long*)(p - 8) = 0x600D; memset(p, 0x5B, size); ++g_live; return p; }
static void Give(void* p) { CHECK(p && ((long*)p)[-2] == 0x600D); if (p) ((long*)p)[-2] = 0; --g_live; }
extern "C" void* __cdecl malloc(unsigned int size) { static char own[60000]; static unsigned int at; if (g_on) { CHECK(size && g_mallocs == g_frees + g_firsts); g_firsts += !g_renderer.Used.First; ++g_mallocs; g_size = size; return Take(size); } void* p = own + at; at += (size + 15) & ~15u; return at < sizeof own ? p : 0; }
extern "C" void __cdecl free(void* p) { if (g_on) { CHECK(p == g_renderer.Used.First && g_mallocs == g_frees + g_firsts + 1); ++g_frees; Give(p); } }
extern "C" void __fastcall FillFloats(Floats* self, int, float* position, unsigned int count, const float* value)
{
    CHECK(self == &g_renderer.Priorities && position == self->Last && count && *value == -1.0f); int n = self->Last - self->First; float* block = (float*)Take((n + count + 1) * 4); memcpy(block, self->First, n * 4); for (unsigned int i = 0; i < count; ++i) block[n + i] = *value;
    if (self->First) Give(self->First); self->First = block; self->Last = block + n + count; self->End = self->Last + 1;
}
'''+al('?_M_fill_insert@?$vector@MV?$allocator@M@std@@@std@@QAEXPAMIABM@Z','@FillFloats@20')+'''extern "C" void __fastcall FillBytes(Bytes* self, int, unsigned char* position, unsigned int count, const unsigned char* value)
{
    CHECK(self == &g_renderer.Flags && position == self->Last && *value == 0); int n = self->Last - self->First; unsigned char* block = (unsigned char*)Take(n + count + 5); memcpy(block, self->First, n); memset(block + n, *value, count);
    if (self->First) Give(self->First); self->First = block; self->Last = block + n + count; self->End = self->Last + 5;
}
'''+al('?_M_fill_insert@?$vector@EV?$allocator@E@std@@@std@@QAEXPAEIABE@Z','@FillBytes@20')+'''static unsigned int g_seed = 11;
static int Any(int n) { g_seed = g_seed * 1103515245 + 12345; return (int)((g_seed >> 16) & 0x7FFF) % n; }
enum { MOST = 41000 }; static long g_used[2000]; static int g_usedCount, g_room; static float g_priorities[MOST]; static int g_priorityCount; static unsigned char g_flags[MOST]; static int g_flagCount;   // the model
static void Flags(int count) { Give(g_renderer.Flags.First); g_renderer.Flags.First = (unsigned char*)Take(count); g_renderer.Flags.Last = g_renderer.Flags.End = g_renderer.Flags.First + count; for (int i = 0; i < count; ++i) g_flags[i] = g_renderer.Flags.First[i] = (unsigned char)(1 + Any(200)); g_flagCount = count; }
static void Run(const unsigned short* textures, long count, float priority)
{
    int i; float p = priority < 0.0f ? 0.0f : priority; int grown = 0;
    for (i = 0; i < count; ++i) {
        int t = textures[i]; if (t >= g_priorityCount) { while (g_priorityCount <= t) g_priorities[g_priorityCount++] = -1.0f; while (g_flagCount <= t) g_flags[g_flagCount++] = 0; g_flagCount = t + 1; }
        if (g_priorities[t] < 0.0f) { if (g_usedCount == g_room) { g_room += g_room ? g_room : 1; ++grown; } g_used[g_usedCount++] = t; g_priorities[t] = p; } else if (g_priorities[t] > p) g_priorities[t] = p;
    }
    bool none = !g_renderer.Used.First; g_mallocs = g_frees = g_firsts = 0; g_on = true; char* level = (char*)_alloca(16); AddTextures(&g_renderer, 0, textures, count, priority); int moved = level - (char*)_alloca(16); g_on = false;
    CHECK(moved == 16 && g_mallocs == grown && g_frees == grown - (none && grown ? 1 : 0)); CHECK(!grown || g_size == (unsigned int)g_room * 4);
    Renderer* r = &g_renderer; CHECK(r->Used.Last - r->Used.First == g_usedCount && r->Used.End - r->Used.First == g_room && !memcmp(r->Used.First, g_used, g_usedCount * 4));
    CHECK(r->Priorities.Last - r->Priorities.First == g_priorityCount && !memcmp(r->Priorities.First, g_priorities, g_priorityCount * 4)); CHECK(r->Flags.Last - r->Flags.First == g_flagCount && !memcmp(r->Flags.First, g_flags, g_flagCount));
    for (i = 0; i < 0x68C; ++i) CHECK(r->Before[i] == 0x5A); for (i = 0; i < 16; ++i) CHECK(r->After[i] == 0x5A); CHECK(g_live == (r->Used.First != 0) + (r->Priorities.First != 0) + (r->Flags.First != 0));
}
int main()
{
    int i, round; unsigned short textures[64]; float priority;
    for (round = 0; round < 60; ++round) {
        memset(&g_renderer, 0x5A, sizeof g_renderer); memset(&g_renderer.Used, 0, 36); g_top = 0; g_live = 0; g_usedCount = g_room = g_priorityCount = g_flagCount = 0; int range = 1 + Any(60);
        for (int call = 0; call < 8; ++call) {
            int count = Any(20); for (i = 0; i < count; ++i) textures[i] = (unsigned short)Any(range); priority = (float)(Any(2000) - 400) / 16.0f; if (Any(9) == 0) priority = -0.0f;
            if (g_flagCount && Any(4) == 0) { Flags(1 + Any(80)); range += Any(30); }
            Run(textures, count, priority);
            if (Any(3) == 0) for (i = 0; i < g_priorityCount; ++i) if (Any(2)) g_priorities[i] = g_renderer.Priorities.First[i] = -1.0f;   // a new frame for some
        }
    }
    Run(textures, 0, 1.0f); Run(textures, -3, 1.0f); textures[0] = 40000; textures[1] = 3; textures[2] = 40000; Run(textures, 3, 2.5f); CHECK(g_used[g_usedCount - 1] != 3 || g_usedCount > 1);
    long bits = 0x7FC00001; memcpy(&priority, &bits, 4); textures[0] = 40001; Run(textures, 1, priority); Run(textures, 1, 1.0f);   // a priority that is no number stays as it is
'''+END('00b67ec0')
def tests():
    import os,re,sys
    from src import LEAF
    sys.path.insert(0,os.environ['KEEP']+'/used2'); out={}
    O=os.environ['L']+'/used2/try/0053cef6.obj'; names=[]
    from names import coff
    N=[x['name'] for x in coff(O)[1].values()]; f=lambda p: next(n for n in N if n.startswith(p))
    X['0053cef6']=re.sub(r'alternatename:\?_M_insert_overflow@[^=]*',lambda m:m[0],X['0053cef6']).replace('ALLOC=',f('?allocate@')+'=').replace('CLEAR=',f('?_M_clear@')+'=')
    X['0053cef6']=re.sub(r'(alternatename:@InsertOverflow@28=)[^"]*',lambda m:m[1]+LEAF['0053cef6'],X['0053cef6'])
    X['007d2260']=X['007d2260'].replace('=ERASE"','='+LEAF['007d2260']+'"')
    return X
