// Behaviour test for 0x00A0D4A0: CInputProcessManager::CInputProcessManager() -- an empty list of input processes, ten queued inputs and none of them in use
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#include "engine/CBaseClassNonCopyable.h"
class CInputProcessManager : public CBaseClassNonCopyable { public: CInputProcessManager(); virtual ~CInputProcessManager(); void RemoveAllInputProcesses(); char Body[0x6F4]; };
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
typedef void* (Any::*Deleting)(unsigned int);
static Deleting SlotOf(void** table, int slot) { union { void* at; Deleting call; } u; u.at = table[slot]; return u.call; }
// Stand-ins.
CBaseClass::CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { Log("CBaseClassNonCopyable::CBaseClassNonCopyable", this); }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { if (g_quiet) { if (this == g_whole) g_quiet = false; } else Log("CBaseClassNonCopyable::~CBaseClassNonCopyable", this); }
void CInputProcessManager::RemoveAllInputProcesses() { Log("CInputProcessManager::RemoveAllInputProcesses", this); }

static void Test()
{
    static double block[0x700 / 8]; char* memory = (char*)block; memset(memory, 0xAB, sizeof block); g_obj = memory; new (memory) CInputProcessManager; EXPECT("CBaseClassNonCopyable::CBaseClassNonCopyable0 ");      // 0x00A0D4A0
    for (int i = 4; i < 0x14; i += 4) CHECK(At<int>(memory, i) == 0);
    CHECK(At<int>(memory, 0x6F4) == 0);
    for (int n = 0; n < 10; ++n) {
        char* input = memory + 0x14 + n * 0xB0; CHECK(At<int>(input, 0) == (int)0xABABABAB && At<int>(input, 4) == (int)0xABABABAB && At<unsigned char>(input, 0xA8) == 0xAB && At<int>(input, 0xAC) == (int)0xABABABAB);
        for (int e = 0; e < 4; ++e) { char* event = input + 8 + e * 0x28; for (int i = 0; i < 0x28; ++i) CHECK((unsigned char)event[i] == (i == 4 ? 0xFF : i == 0x26 ? 0 : 0xAB)); }   // each event: player -1, not valid
    }
    void** table = *(void***)memory;
    for (unsigned int flag = 0; flag < 2; ++flag) {                               // 0x00A0D950
        *(void***)memory = table; CHECK((((Any*)memory)->*SlotOf(table, 0))(flag) == memory);
        if (flag) EXPECT("CInputProcessManager::RemoveAllInputProcesses0 CBaseClassNonCopyable::~CBaseClassNonCopyable0 delete "); else EXPECT("CInputProcessManager::RemoveAllInputProcesses0 CBaseClassNonCopyable::~CBaseClassNonCopyable0 ");
    }
    *(void***)memory = table; ((CInputProcessManager*)memory)->CInputProcessManager::~CInputProcessManager(); EXPECT("CInputProcessManager::RemoveAllInputProcesses0 CBaseClassNonCopyable::~CBaseClassNonCopyable0 ");   // 0x00A0D810
}

int main()
{
    Test();
    printf(g_fails ? "00a0d4a0_TEST FAIL\n" : "00a0d4a0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
