// Behaviour test of 0x00DF5C90, CQ_TraderConflictEvilScript::CQ_TraderConflictEvilScript(CScriptDataBase*, CGameScriptInterfaceBase&), run on the row's own object.
// Expected from the code of Fable.exe: CScriptBase's constructor first; then the game at +0x40, the data at +0x44, the class table, an empty vector at +0x48 and last a timer of pDSTGame (slot 87,
// RegisterTimer) at +0x6C. Slot 0 of the table (0x00DFA080) undoes the timer, the vector and the base in this order and frees the script when bit 0 of the flag is set; slots 1 to 4 are RegisterMain,
// Main and Init of the class and OnPersist of CScriptBase.
#include <cstdio>
#include <cstring>
#include <malloc.h>
static int g_fails;
static void Fail(int line) { if (++g_fails < 20) printf("line %d\n", line); }
#define CHECK(x) do { if (!(x)) Fail(__LINE__); } while (0)
typedef unsigned long D;
extern "C" void* __fastcall Construct(D* script, int, void* data, void* game);
#pragma comment(linker, "/alternatename:@Construct@16=??0CQ_TraderConflictEvilScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z")
extern "C" void* const ScriptTable[5];
#pragma comment(linker, "/alternatename:_ScriptTable=??_7CQ_TraderConflictEvilScript@NScript@@6B@")
static D g_memory[44]; static D* const g_script = g_memory + 8; static char g_log[40];
static void Log(char c) { int n = strlen(g_log); if (n < 38) { g_log[n] = c; g_log[n + 1] = 0; } }
static void* g_gameTable[88]; static struct Game { void** Table; } g_game = { g_gameTable };
extern "C" Game* DstGame; Game* DstGame = &g_game;
#pragma comment(linker, "/alternatename:?pDSTGame@@3PAVCGameScriptInterfaceBase@@A=_DstGame")
static long __fastcall RegisterTimer(Game* game) { CHECK(game == &g_game && g_script[18] == 0 && g_script[27] == 0x5A00001B + 8); Log('r'); return 4711; }
extern "C" void* __fastcall StubBase(D* script) { CHECK(script == g_script && script[16] == 0x5A000018); Log('b'); script[0] = 0x77; script[1] = 0x78; return 0; }
#pragma comment(linker, "/alternatename:??0CScriptBase@@QAE@XZ=@StubBase@4")
extern "C" void __fastcall StubTimerGone(D* timer) { CHECK(timer == g_script + 27); Log('t'); }
#pragma comment(linker, "/alternatename:??1CTimer@@QAE@XZ=@StubTimerGone@4")
extern "C" void __fastcall StubVectorGone(D* vector) { CHECK(vector == g_script + 18); Log('v'); }
#pragma comment(linker, "/alternatename:??1?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@QAE@XZ=@StubVectorGone@4")
extern "C" void __fastcall StubBaseGone(D* script) { CHECK(script == g_script); Log('B'); }
#pragma comment(linker, "/alternatename:??1CScriptBase@@UAE@XZ=@StubBaseGone@4")
void __cdecl operator delete(void* p) { CHECK(p == g_script); Log('d'); }
extern "C" void StubRegisterMain() { } extern "C" void StubMain() { Log('m'); } extern "C" void StubInit() { Log('i'); } extern "C" void StubPersist() { Log('p'); }
#pragma comment(linker, "/alternatename:?RegisterMain@CQ_TraderConflictEvilScript@NScript@@UAEXXZ=_StubRegisterMain")
#pragma comment(linker, "/alternatename:?Main@CQ_TraderConflictEvilScript@NScript@@UAEXXZ=_StubMain")
#pragma comment(linker, "/alternatename:?Init@CQ_TraderConflictEvilScript@NScript@@UAEXXZ=_StubInit")
#pragma comment(linker, "/alternatename:?OnPersist@CScriptBase@@UAEXAAVCPersistContext@@@Z=_StubPersist")
extern "C" void Never() { Fail(__LINE__); }
#pragma comment(linker, "/alternatename:?Init@CScriptBase@@MAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?Main@CScriptBase@@MAEXXZ=_Never")
#pragma comment(linker, "/alternatename:?RegisterMain@CScriptBase@@MAEXXZ=_Never")
typedef void* (__fastcall* Slot0)(void* self, int, unsigned int flag);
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
    printf(g_fails ? "00df5c90_TEST FAIL\n" : "00df5c90_TEST PASS\n"); return g_fails ? 1 : 0;
}
