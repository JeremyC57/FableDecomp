// Behaviour test for 0x00713140: NTCScriptedControl::CActionDoCreatureAction::CActionDoCreatureAction(const CCreatureActionBase& action) -- an action that hands a clone of the creature action to its creature
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE
#define FABLE_RETAIL_VT_CTCSCRIPTEDCONTROL_ACTIONBASE
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE_INLINE_CTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CCountedPointer.h"
#include "engine/CCreatureActionBase.h"
#include "engine/NTCScriptedControl_CActionDoCreatureAction.h"
#include "engine/CDateAndTime.h"
#ifndef FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR
#endif
#include "engine/C3DVector.h"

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
// Stand-ins.
CBaseClass::CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { Log("CBaseClassNonCopyable::CBaseClassNonCopyable", this); }
CCharString::CCharString(const CCharString&) { *(void**)this = 0; }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { if (g_quiet) { if (this == g_whole) g_quiet = false; } else Log("CBaseClassNonCopyable::~CBaseClassNonCopyable", this); }
CBaseObject::~CBaseObject() { }
CCharString NTCScriptedControl::CActionDoCreatureAction::GetActionName() const { Log("NTCScriptedControl::CActionDoCreatureAction::GetActionName", this); return *(const CCharString*)g_blob; }
void NTCScriptedControl::CActionDoCreatureAction::OnActivate() { Log("NTCScriptedControl::CActionDoCreatureAction::OnActivate", this); }
void CTCScriptedControl::CActionBase::OnAdd() { Log("CTCScriptedControl::CActionBase::OnAdd", this); }
void CTCScriptedControl::CActionBase::OnCleanup() { Log("CTCScriptedControl::CActionBase::OnCleanup", this); }
void NTCScriptedControl::CActionDoCreatureAction::Update() { Log("NTCScriptedControl::CActionDoCreatureAction::Update", this); }
void CBaseObject::Validate() const { Log("CBaseObject::Validate", this); }

static const Slot g_slots[] = {                       // class table 0x01265838 of Fable.exe
    { 1, 0, "NTCScriptedControl::CActionDoCreatureAction::Update" },
    { 2, 0, "NTCScriptedControl::CActionDoCreatureAction::OnActivate" },
    { 3, 0, "CTCScriptedControl::CActionBase::OnAdd" },
    { 4, 1, "NTCScriptedControl::CActionDoCreatureAction::GetActionName" },
    { 5, 0, "CTCScriptedControl::CActionBase::OnCleanup" },
    { 0, 0, 0 } };
static void* g_clone; static void* __fastcall Clone(void* self) { strcat(g_log, "clone "); return g_clone; }
static void Test()
{
    static void* table[12]; table[11] = (void*)Clone; void* action = table; char* memory = Memory(0xAB); g_clone = 0; new (memory) NTCScriptedControl::CActionDoCreatureAction(*(const CCreatureActionBase*)&action);
    EXPECT("CBaseClassNonCopyable::CBaseClassNonCopyable0 clone "); CHECK(At<int>(memory, 4) == 0 && At<unsigned short>(memory, 8) == 0 && At<int>(memory, 0xC) == 0 && At<unsigned char>(memory, 0x10) == 0 && At<int>(memory, 0x14) == 0 && At<int>(memory, 0x18) == 0);
    g_clone = g_blob; new (memory) NTCScriptedControl::CActionDoCreatureAction(*(const CCreatureActionBase*)&action); g_log[0] = 0; CHECK(At<void*>(memory, 0x14) == g_blob && ((long*)At<void*>(memory, 0x18))[0] == 1);      // the clone, held once
    CHECK(At<unsigned>(memory, 0x1C) == 0xABABABABu); CheckTable(memory, g_slots);
}

int main()
{
    Test();
    printf(g_fails ? "00713140_TEST FAIL\n" : "CActionDoCreatureAction_00713140_TEST PASS\n");
    return g_fails ? 1 : 0;
}
