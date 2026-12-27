// Behaviour test for 0x00903590: NTCScriptedControl::CActionPlayCombatAnimation::CActionPlayCombatAnimation(animation, use_physics, add_as_queued_action, ...) -- a scripted action that plays a combat animation: the arguments, not played yet
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE_INLINE_CTOR
#define FABLE_RETAIL_VT_CTCSCRIPTEDCONTROL_ACTIONBASE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/NTCScriptedControl_CActionPlayCombatAnimation.h"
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
// Calls one function of a class table with zeros for its arguments (the first one a place for a result).
static void CallSlot(void* object, int slot, int words)
{
    union { void* at; void (Any::*f0)(); void (Any::*f1)(void*); void (Any::*f2)(void*, int); void (Any::*f3)(void*, int, int); void (Any::*f4)(void*, int, int, int); void (Any::*f5)(void*, int, int, int, int); void (Any::*f6)(void*, int, int, int, int, int); void (Any::*f7)(void*, int, int, int, int, int, int); } u;
    u.at = (*(void***)object)[slot]; Any* any = (Any*)object; g_last = "";
    switch (words) {
    case 0: (any->*u.f0)(); break;
    case 1: (any->*u.f1)(g_blob); break;
    case 2: (any->*u.f2)(g_blob, 0); break;
    case 3: (any->*u.f3)(g_blob, 0, 0); break;
    case 4: (any->*u.f4)(g_blob, 0, 0, 0); break;
    case 5: (any->*u.f5)(g_blob, 0, 0, 0, 0); break;
    case 6: (any->*u.f6)(g_blob, 0, 0, 0, 0, 0); break;
    case 7: (any->*u.f7)(g_blob, 0, 0, 0, 0, 0, 0); break;
    }
}
struct Slot { int index; int words; const char* function; };
static void CheckTable(void* object, const Slot* slots)
{
    for (; slots->function; ++slots) { CallSlot(object, slots->index, slots->words); if (strcmp(g_last, slots->function)) { ++g_fails; printf("slot %d: %s, expected %s\n", slots->index, g_last, slots->function); } }
    g_log[0] = 0;
}
static void* g_string[1] = { (void*)0x1234 };
// Stand-ins.
CBaseClass::CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { Log("CBaseClassNonCopyable::CBaseClassNonCopyable", this); }
CCharString::CCharString(const CCharString& other) { PStringData = other.PStringData; if (&other != (const CCharString*)g_blob) Log("string+", this); }
CCharString::CCharString(const char* text, long length) { CHECK(length == -1); PStringData = 0; Log("text+", this); strcat(g_log, text); strcat(g_log, " "); }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { if (g_quiet) { if (this == g_whole) g_quiet = false; } else Log("CBaseClassNonCopyable::~CBaseClassNonCopyable", this); }
CCharString::~CCharString() { Log("string-", this); }
CCharString NTCScriptedControl::CActionPlayCombatAnimation::GetActionName() const { Log("NTCScriptedControl::CActionPlayCombatAnimation::GetActionName", this); return *(const CCharString*)g_blob; }
void NTCScriptedControl::CActionPlayCombatAnimation::OnActivate() { Log("NTCScriptedControl::CActionPlayCombatAnimation::OnActivate", this); }
void CTCScriptedControl::CActionBase::OnAdd() { Log("CTCScriptedControl::CActionBase::OnAdd", this); }
void CTCScriptedControl::CActionBase::OnCleanup() { Log("CTCScriptedControl::CActionBase::OnCleanup", this); }
void NTCScriptedControl::CActionPlayCombatAnimation::Update() { Log("NTCScriptedControl::CActionPlayCombatAnimation::Update", this); }

static const Slot g_slots[] = {                       // class table 0x0128D728 of Fable.exe
    { 1, 0, "NTCScriptedControl::CActionPlayCombatAnimation::Update" },
    { 2, 0, "NTCScriptedControl::CActionPlayCombatAnimation::OnActivate" },
    { 3, 0, "CTCScriptedControl::CActionBase::OnAdd" },
    { 4, 1, "NTCScriptedControl::CActionPlayCombatAnimation::GetActionName" },
    { 5, 0, "CTCScriptedControl::CActionBase::OnCleanup" },
    { 0, 0, 0 } };
static void Test()
{
    char* memory = Memory(0xAB); new (memory) NTCScriptedControl::CActionPlayCombatAnimation(*(const CCharString*)g_string, true, false, true, false, true); EXPECT("CBaseClassNonCopyable::CBaseClassNonCopyable0 string+10 "); CHECK(sizeof(NTCScriptedControl::CActionPlayCombatAnimation) == 0x18);
    CHECK(At<int>(memory, 4) == 0 && At<unsigned char>(memory, 8) == 0 && At<unsigned char>(memory, 9) == 0 && At<unsigned short>(memory, 10) == 0xABAB);     // no script, not active, not ended
    CHECK(At<unsigned char>(memory, 0xC) == 0 && At<unsigned char>(memory, 0xD) == 1 && At<int>(memory, 0x10) == 0x1234 && At<unsigned>(memory, 0x14) == 0x1000100);
    new (memory) NTCScriptedControl::CActionPlayCombatAnimation(*(const CCharString*)g_string, false, true, false, false, false); g_log[0] = 0; CHECK(At<unsigned char>(memory, 0xD) == 0 && At<unsigned>(memory, 0x14) == 1);
    new (memory) NTCScriptedControl::CActionPlayCombatAnimation(*(const CCharString*)g_string, false, false, false, true, false); g_log[0] = 0; CHECK(At<unsigned>(memory, 0x14) == 0x10000);
    new (memory) NTCScriptedControl::CActionPlayCombatAnimation(*(const CCharString*)g_string, true, false, false, false, false); g_log[0] = 0; CHECK(At<unsigned char>(memory, 0xD) == 1 && At<unsigned>(memory, 0x14) == 0);
    CHECK(At<unsigned>(memory, 0x18) == 0xABABABABu); CheckTable(memory, g_slots);
}

int main()
{
    Test();
    printf(g_fails ? "00903590_TEST FAIL\n" : "00903590_TEST PASS\n");
    return g_fails ? 1 : 0;
}
