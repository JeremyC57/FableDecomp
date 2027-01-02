// Behaviour test of 0x006D4D10, CIntelligentPointer<CThingAICreature>::CIntelligentPointer(CIntelligentPointer<CThingAICreature>&), run on the row's own object.
// Expected from the code of Fable.exe: the base constructor of the new pointer, then the vtable of this class, then the item of the source goes into the new pointer; also a null item. The
// source stays. The new pointer is returned.
#include <cstdio>
#include <cstring>
#include <malloc.h>
struct Pointer { const void* Table; void* Data; };
static Pointer g_new[3], g_source; static int g_item, g_fails; static void* g_give; static char g_log[80]; extern "C" const void* const Vtable[1];
static void Log(const char* text) { if (strlen(g_log) + strlen(text) < sizeof g_log) strcat(g_log, text); }
extern "C" void* __fastcall StubBase(Pointer* p) { Log(p == &g_new[1] ? "base " : "base-wrong "); p->Table = &g_fails; p->Data = 0; return p; }
extern "C" void* __fastcall StubGet(const Pointer* p) { Log(p == &g_source ? "get " : "get-wrong "); if (g_new[1].Table != Vtable) Log("vtable-late "); return g_give; }
extern "C" void __fastcall StubSet(Pointer* p, int, void* item) { Log(p == &g_new[1] ? "set " : "set-wrong "); p->Data = item; }
extern "C" void __fastcall StubEnd(Pointer*) { Log("destructor "); }
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@StubBase@4")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@StubGet@4")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@StubSet@12")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@StubEnd@4")
#pragma comment(linker, "/alternatename:_Vtable=??_7?$CIntelligentPointer@VCThingAICreature@@@@6B@")
extern "C" void* __fastcall Function(Pointer* self, int, Pointer* source);
#pragma comment(linker, "/alternatename:@Function@12=??$?0VCThingAICreature@@@?$CIntelligentPointer@VCThingAICreature@@@@QAE@AAV0@@Z")
int main()
{
    for (int run = 0; run < 2; ++run) {
        memset(g_new, 0x5A, sizeof g_new); g_source.Table = &g_item; g_source.Data = &g_log; g_give = run ? 0 : &g_item; g_log[0] = 0;
        char* level = (char*)_alloca(16); void* result = Function(&g_new[1], 0, &g_source); if (level - (char*)_alloca(16) != 16) Log("stack ");
        if (strcmp(g_log, "base get set ") || result != &g_new[1] || g_new[1].Table != Vtable || g_new[1].Data != g_give || g_source.Table != &g_item || g_source.Data != &g_log || g_new[0].Data != (void*)0x5A5A5A5A || g_new[2].Table != (void*)0x5A5A5A5A) { ++g_fails; printf("run %d: %s\n", run, g_log); }
    }
    printf(g_fails ? "006d4d10_TEST FAIL\n" : "006d4d10_TEST PASS\n"); return g_fails ? 1 : 0;
}
