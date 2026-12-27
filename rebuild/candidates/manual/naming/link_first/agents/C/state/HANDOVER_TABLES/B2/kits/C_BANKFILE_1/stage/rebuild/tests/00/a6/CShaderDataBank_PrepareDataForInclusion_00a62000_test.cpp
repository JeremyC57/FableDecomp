// Behaviour test for 0x00A62000: CShaderDataBank::PrepareDataForInclusion(..) -- does nothing; the state block that is passed by value is released
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKSTATEBLOCK_INLINE_DTOR
#define FABLE_RETAIL_CSHADERBANKSTATEBLOCK
#define FABLE_RETAIL_CSHADERBANKSTATEBLOCK_IMPLICIT_DTOR
#define FABLE_RETAIL_CSHADERDATABANK_CTOR
#define FABLE_RETAIL_VT_CSHADERDATABANK
#include "fable_string.h"
#include "engine/CShaderDataBank.h"
#include "engine/CDateAndTime.h"

static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static unsigned char g_blob[0x400];
static char* g_obj; static char g_log[4096]; static const char* g_last; static bool g_quiet; static const void* g_whole;
static void Log(const char* what, const void* where)            // who ran, and for which offset of the object
{
    g_last = what; if (g_quiet) return;
    unsigned offset = (unsigned)((const char*)where - g_obj);
    if (offset < 0x400) sprintf(g_log + strlen(g_log), "%s%x ", what, offset); else sprintf(g_log + strlen(g_log), "%s- ", what);
}
// The stand-in of a constructor whose base classes noted themselves for the same place: their notes are taken out again.
static void Instead(const char* what, const void* where)
{
    static const char* const base[] = { "CBankFile::CBankFile", "CBaseClassNonCopyable::CBaseClassNonCopyable" }; char s[128];
    for (int i = 0; i < 2; ++i) { sprintf(s, "%s%x ", base[i], (unsigned)((const char*)where - g_obj)); size_t n = strlen(s), m = strlen(g_log); if (m >= n && strcmp(g_log + m - n, s) == 0) g_log[m - n] = 0; }
    Log(what, where);
}
static void Whole(const char* what, const void* where) { Log(what, where); if (!g_quiet) { g_quiet = true; g_whole = where; } }   // a destructor with base classes: they stay quiet up to the last one
template<class T> static T& At(void* p, int offset) { return *(T*)((char*)p + offset); }
void __cdecl operator delete(void* p) { if (!g_quiet) strcat(g_log, "delete "); if (p != g_obj) free(p); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char* Memory(int fill) { static double block[0x400 / 8]; memset(block, fill, sizeof block); g_obj = (char*)block; g_log[0] = 0; g_quiet = false; return g_obj; }
class Any { };
static void __fastcall Release(void* data) { CHECK(data == g_blob); strcat(g_log, "Release "); }
static void* Info(long references) { void** p = (void**)malloc(12); p[0] = (void*)references; p[1] = (void*)Release; p[2] = g_blob; return p; }   // the count block of a counted pointer
// Stand-ins.

struct Probe : CShaderDataBank { Probe(); void Run(const CCountedPointer<CBankStateBlock>& state) { CShaderDataBank::PrepareDataForInclusion(0, *(CArray<CCharString>*)g_blob, 0, state, *(CDataOutputStream*)g_blob, *(CDataOutputStream*)g_blob); } };      // reaches the protected functions; never constructed
static void Test()
{
    Probe* bank = (Probe*)Memory(0); static double room; CCountedPointer<CBankStateBlock>& state = *(CCountedPointer<CBankStateBlock>*)&room;
    state.Info = (CCPPointerInfo*)Info(1); bank->Run(state);                      // the copy goes, the caller's pointer stays
    CHECK(state.Info->RefCount == 1); EXPECT("");
    state.Info->RefCount = 0; bank->Run(state);                                   // the copy is the last owner
    EXPECT("Release delete ");
    state.Info = 0; bank->Run(state); EXPECT("");
}

int main()
{
    Test();
    printf(g_fails ? "00a62000_TEST FAIL\n" : "PDFI_PARITY_OK\n");
    return g_fails ? 1 : 0;
}
