// Behaviour test for 0x00714D30: NTCScriptedControl::CActionTalkBase::OnAdd() -- when the target has to listen and is another thing with a scripted control, a new conversation starts and the target gets a CActionTalkedTo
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
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ADD_ACTION
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29
#define FABLE_RETAIL_SUBTITLE_GETMESSAGES_PASS30
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_VT_CTCSCRIPTEDCONTROL_ACTIONBASE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/NTCScriptedControl_CActionTalkBase.h"
#include "engine/NTCScriptedControl_CScriptConversation.h"
#include "engine/NTCScriptedControl_CActionTalkedTo.h"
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
// The script thing of an action: a class table of the test, whose functions answer what the test sets.
static bool g_null, g_dead; static void* g_pthing;
static bool __fastcall IsNull(void* self) { Log("null?", self); return g_null; }
static bool __fastcall IsDead(void* self) { Log("dead?", self); return g_dead; }
static void __fastcall Attach(void* self) { Log("attach", self); }
static void* __fastcall GetPThing(void* self) { Log("thing?", self); return g_pthing; }
static void** ThingTable() { static void* t[79]; t[11] = (void*)GetPThing; t[71] = (void*)Attach; t[76] = (void*)IsDead; t[77] = (void*)IsNull; return t; }
typedef void* (Any::*Deleting)(unsigned int);
static Deleting SlotOf(void** table, int slot) { union { void* at; Deleting call; } u; u.at = table[slot]; return u.call; }
static void* g_new; static void* g_new2; static int g_none; static void* g_action;
void* __cdecl operator new(size_t size) { sprintf(g_log + strlen(g_log), "new%x ", (unsigned)size); void* p = size == 8 && g_none == 1 || size == 0x20 && g_none == 2 ? 0 : malloc(size); if (size == 8) g_new = p; if (size == 0x20) g_new2 = p; return p; }
// Stand-ins for two functions, under their own names for the linker.
extern "C" void __fastcall AddTheAction(void* control, int, void* action) { CHECK(control == (void*)0x700); g_action = action; strcat(g_log, action ? "add " : "add0 "); }
extern "C" void* __fastcall MakeTalkedTo(void* action, int, void* talker, void* conversation) { CHECK(action == g_new2 && talker == (void*)0x900 && conversation == At<void*>(g_obj, 0x40)); strcat(g_log, "talkedto "); return action; }
#pragma comment(linker, "/alternatename:??0CActionTalkedTo@NTCScriptedControl@@QAE@AAVCThing@@AAVCScriptConversation@1@@Z=@MakeTalkedTo@16")
#pragma comment(linker, "/alternatename:?AddAction@CTCScriptedControl@@QAEXPAVCActionBase@1@@Z=@AddTheAction@12")
// Stand-ins.
CBaseClass::CBaseClass() { }
CBaseObject::CBaseObject() { Log("CBaseObject::CBaseObject", this); }
CBaseClass::~CBaseClass() { }
CBaseObject::~CBaseObject() { Log("CBaseObject::~CBaseObject", this); }
void CBaseObject::Validate() const { Log("CBaseObject::Validate", this); }

static void Test()
{
    static int component[4] = { 0x1F, 0x700, 0x20, 0x800 }, script[2] = { 0, 0x900 };       // the control 0x700 of the target; the parent thing 0x900 of the action's own control
    for (int k = 0; k < 6; ++k) {
        char* memory = Memory(0); g_new = g_new2 = 0; g_action = (void*)1; At<void*>(memory, 4) = script; At<void*>(memory, 0xC) = ThingTable(); At<unsigned char>(memory, 0x6E) = k != 0;
        g_pthing = k == 1 ? (void*)0x900 : g_blob; At<unsigned>(g_blob, 0x20) = k == 2 ? 0x7FFFFFFFu : 0x80000000u; At<void*>(g_blob, 0x44) = component; At<void*>(g_blob, 0x48) = component + 4; g_none = k == 4 ? 1 : k == 5 ? 2 : 0;
        ((NTCScriptedControl::CActionTalkBase*)memory)->NTCScriptedControl::CActionTalkBase::OnAdd();
        static const char* const want[6] = { "", "thing?c ", "thing?c thing?c ", "thing?c thing?c new8 CBaseObject::CBaseObject- newc new20 talkedto add ", "thing?c thing?c new8 new20 talkedto add ", "thing?c thing?c new8 CBaseObject::CBaseObject- newc new20 add0 " };
        EXPECT(want[k]);          // not asked to listen; the target is the talker; the target has no control; all of it; no memory for the conversation; none for the action
        if (k >= 3) CHECK(At<void*>(memory, 0x40) == (k == 4 ? 0 : g_new) && (At<void*>(memory, 0x44) == 0) == (k == 4) && g_action == g_new2);
    }
    for (int flag = 0; flag < 2; ++flag) {                                               // the deleting destructor of the conversation
        char* memory = Memory(0); g_none = 0; At<void*>(memory, 4) = script; At<void*>(memory, 0xC) = ThingTable(); At<unsigned char>(memory, 0x6E) = 1; g_pthing = g_blob; At<unsigned>(g_blob, 0x20) = 0x80000000u;
        ((NTCScriptedControl::CActionTalkBase*)memory)->NTCScriptedControl::CActionTalkBase::OnAdd(); void* talk = g_new; CallSlot(talk, 1, 0); CHECK(strcmp(g_last, "CBaseObject::Validate") == 0); g_log[0] = 0;
        CHECK((((Any*)talk)->*SlotOf(*(void***)talk, 0))(flag) == talk); if (flag) EXPECT("CBaseObject::~CBaseObject- delete "); else EXPECT("CBaseObject::~CBaseObject- ");
    }
}

int main()
{
    Test();
    printf(g_fails ? "00714d30_TEST FAIL\n" : "00714d30_TEST PASS\n");
    return g_fails ? 1 : 0;
}
