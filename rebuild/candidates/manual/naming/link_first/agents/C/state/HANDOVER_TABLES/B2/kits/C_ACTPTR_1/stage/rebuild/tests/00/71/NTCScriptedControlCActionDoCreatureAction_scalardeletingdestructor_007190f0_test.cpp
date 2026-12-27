// Behaviour test for 0x007190F0: NTCScriptedControl::CActionDoCreatureAction's deleting destructor -- the destructor, then the memory when bit 0 of the flags is set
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
typedef void* (Any::*Deleting)(unsigned int);
static Deleting SlotOf(void** table, int slot) { union { void* at; Deleting call; } u; u.at = table[slot]; return u.call; }
static void* __fastcall Clone(void*) { return 0; }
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

static void Test()
{
    static void* table[12]; for (int k = 0; k < 6; ++k) {
        char* memory = Memory(0xAB); table[11] = (void*)Clone; void* action = table; new (memory) NTCScriptedControl::CActionDoCreatureAction(*(const CCreatureActionBase*)&action); g_log[0] = 0;
        long* block = (long*)Info(k >> 2 ? 2 : 1); At<void*>(memory, 0x18) = (k & 2) || k >> 2 ? block : 0;
        CHECK((((Any*)memory)->*SlotOf(*(void***)memory, 0))(k & 1) == memory); char want[128]; sprintf(want, "%sCBaseClassNonCopyable::~CBaseClassNonCopyable0 %s", (k & 2) ? "Release delete " : "", (k & 1) ? "delete " : ""); EXPECT(want); if (k >> 2) CHECK(block[0] == 1);
    }
}

int main()
{
    Test();
    printf(g_fails ? "007190f0_TEST FAIL\n" : "AUTO_TINY_007190f0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
