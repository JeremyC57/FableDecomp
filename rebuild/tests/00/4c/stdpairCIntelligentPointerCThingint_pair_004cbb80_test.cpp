// Behaviour test of 0x004CBB80, the constructor of pair<CIntelligentPointer<CThing>, CTCBase*>, run on the row's own object.
// Expected from the code of Fable.exe: the base constructor of the first member, then the vtable of CIntelligentPointer<CThing>, then the item of the source goes into it; also a null item.
// Then the second member. The sources stay. The pair is returned.
#include <cstdio>
#include <cstring>
#include <setjmp.h>
static jmp_buf g_before, g_after;
static bool Kept() { return !memcmp(g_before, g_after, 20); }   // ebp, ebx, edi, esi and esp of the caller
static int g_fails; static char g_log[4000];
static void Log(const char* text) { if (strlen(g_log) + strlen(text) < sizeof g_log) strcat(g_log, text); }
struct Pointer { const void* Table; void* Data; };
struct Pair { Pointer First; void* Second; };
static Pair g_new[3]; static Pointer g_source; static void* g_second; static int g_item; static void* g_give; extern "C" const void* const Vtable[1];
extern "C" void* __fastcall StubBase(Pointer* p) { Log(p == &g_new[1].First ? "base " : "base-wrong "); p->Table = &g_fails; p->Data = 0; return p; }
extern "C" void* __fastcall StubGet(const Pointer* p) { Log(p == &g_source ? "get " : "get-wrong "); if (g_new[1].First.Table != Vtable) Log("vtable-late "); return g_give; }
extern "C" void __fastcall StubSet(Pointer* p, int, void* item) { Log(p == &g_new[1].First ? "set " : "set-wrong "); p->Data = item; g_second = &g_item; }   // the second member is read after this
extern "C" void __fastcall StubEnd(Pointer*) { Log("destructor "); }
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@StubBase@4")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@StubGet@4")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@StubSet@12")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@StubEnd@4")
#pragma comment(linker, "/alternatename:_Vtable=??_7?$CIntelligentPointer@VCThing@@@@6B@")
extern "C" void* __fastcall Function(Pair* self, int, Pointer* source, void** second);
#pragma comment(linker, "/alternatename:@Function@16=??0?$pair@V?$CIntelligentPointer@VCThing@@@@PAVCTCBase@@@std@@QAE@ABV?$CIntelligentPointer@VCThing@@@@ABQAVCTCBase@@@Z")
int main()
{
    for (int run = 0; run < 2; ++run) {
        memset(g_new, 0x5A, sizeof g_new); g_source.Table = &g_item; g_source.Data = &g_log; g_second = 0; g_give = run ? 0 : &g_source; g_log[0] = 0;
        setjmp(g_before); void* result = Function(&g_new[1], 0, &g_source, &g_second); setjmp(g_after); if (!Kept()) Log("registers ");
        if (strcmp(g_log, "base get set ") || result != &g_new[1] || g_new[1].First.Table != Vtable || g_new[1].First.Data != g_give || g_new[1].Second != &g_item || g_second != &g_item || g_source.Table != &g_item || g_source.Data != &g_log
            || g_new[0].Second != (void*)0x5A5A5A5A || g_new[2].First.Table != (void*)0x5A5A5A5A) { ++g_fails; printf("run %d: %s\n", run, g_log); }
    }
    printf(g_fails ? "004cbb80_TEST FAIL\n" : "004cbb80_TEST PASS\n"); return g_fails ? 1 : 0;
}
