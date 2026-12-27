// Behaviour test for 0x0071A500: NTCScriptedControl::CActionOverheadTalkToThing::GetActionName() const -- "CActionOverheadTalkToThing"
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_SCRIPTEDTHING_ACTION_OWNERS
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE_INLINE_CTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29
#define FABLE_RETAIL_SUBTITLE_GETMESSAGES_PASS30
#define FABLE_RETAIL_VT_CTCSCRIPTEDCONTROL_ACTIONBASE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/NTCScriptedControl_CScriptConversation.h"
#include "engine/NTCScriptedControl_CActionOverheadTalkToThing.h"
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
// Stand-ins.
CCharString::CCharString(const CCharString& other) { PStringData = other.PStringData; if (&other != (const CCharString*)g_blob) Log("string+", this); }
CCharString::CCharString(const char* text, long length) { CHECK(length == -1); PStringData = 0; Log("text+", this); strcat(g_log, text); strcat(g_log, " "); }
CCharString::~CCharString() { Log("string-", this); }

static void Test()
{
    char* memory = Memory(0); g_obj = 0; { CCharString name = ((const NTCScriptedControl::CActionOverheadTalkToThing*)memory)->NTCScriptedControl::CActionOverheadTalkToThing::GetActionName(); CHECK(strcmp(g_log, "text+- CActionOverheadTalkToThing ") == 0); g_log[0] = 0; }
    EXPECT("string-- ");
}

int main()
{
    Test();
    printf(g_fails ? "0071a500_TEST FAIL\n" : "0071a500_TEST PASS\n");
    return g_fails ? 1 : 0;
}
