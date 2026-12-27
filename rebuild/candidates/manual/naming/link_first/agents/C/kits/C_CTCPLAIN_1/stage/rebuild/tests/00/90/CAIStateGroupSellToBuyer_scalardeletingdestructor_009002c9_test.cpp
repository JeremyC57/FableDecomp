// Behaviour test for 0x009002C9: CAIStateGroup_SellToBuyer's deleting destructor -- the destructor, then the memory when bit 0 of the flags is set
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#define FABLE_RETAIL_CAISTATEGROUP_SELLTOBUYER_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_SELLTOBUYER_IMPLICIT_CTOR   // R1
#include "engine/CAIStateGroup_SellToBuyer.h"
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
static char g_thing[0x400]; static void** g_table;                                 // a thing; the class table that the object had at the first call
static int g_pair[4];
static void Component(int type, void* component) { memset(g_thing + 0x20, 0, 0x24); if (component) *(unsigned long*)(g_thing + 0x20 + 4 * (type >> 5)) = 1UL << (type & 31); g_pair[0] = type; g_pair[1] = (int)component; At<void*>(g_thing, 0x44) = g_pair; At<void*>(g_thing, 0x48) = g_pair + 2; }   // CThing::UsingComponents and Components: one component or none
static void Seen(const char* what, const void* where) { if (!g_table) g_table = *(void***)g_obj; Log(what, where); }
void* __cdecl operator new(size_t size) { return malloc(size); }
// Stand-ins.
CAIStateGroupBase::CAIStateGroupBase() { }
CBaseClass::CBaseClass() { }
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData((CBaseObjectPointer*)0x55) { Log("ptr+", this); }
CCharString::CCharString() { }
CBaseClass::~CBaseClass() { Log("group-", this); }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Seen("ptr-", this); }
CCharString::~CCharString() { }
bool CAIStateGroupBase::AllowPriorityOverlap() { Log("CAIStateGroupBase::AllowPriorityOverlap", this); return false; }
void CAIStateGroupBase::Cleanup() { Log("CAIStateGroupBase::Cleanup", this); }
void CAIStateGroup_SellToBuyer::Cleanup() { Log("CAIStateGroup_SellToBuyer::Cleanup", this); }
CCharString const * CAIStateGroupBase::GetDebugText() const { Log("CAIStateGroupBase::GetDebugText", this); return 0; }
EAIStateGroupType CAIStateGroupBase::GetStateGroupType() const { Log("CAIStateGroupBase::GetStateGroupType", this); return (EAIStateGroupType)0; }
bool CAIStateGroupBase::InitCreaturePosition() { Log("CAIStateGroupBase::InitCreaturePosition", this); return false; }
void CAIStateGroupBase::InitStateGroup(CWorld const &, CThingAICreature &) { Log("CAIStateGroupBase::InitStateGroup", this); }
void CAIStateGroupBase::Initialise(CAIBrain &, CThingAICreature &, long, EScriptAIPriority, CCharString const &) { Log("CAIStateGroupBase::Initialise", this); }
bool CAIStateGroupBase::IsRunnable() { Log("CAIStateGroupBase::IsRunnable", this); return false; }
bool CAIStateGroup_SellToBuyer::IsRunnable() { Log("CAIStateGroup_SellToBuyer::IsRunnable", this); return false; }
bool CAIStateGroupBase::IsStillValid() const { Log("CAIStateGroupBase::IsStillValid", this); return false; }
bool CAIStateGroupBase::IsTimingCritical() const { Log("CAIStateGroupBase::IsTimingCritical", this); return false; }
void CAIStateGroupBase::OnActivate() { Log("CAIStateGroupBase::OnActivate", this); }
void CAIStateGroupBase::OnReplace() { Log("CAIStateGroupBase::OnReplace", this); }
void CAIStateGroup_SellToBuyer::Update() { Log("CAIStateGroup_SellToBuyer::Update", this); }

static void Test()
{
    CAIStateGroupBase* group = CAIStateGroup_SellToBuyer::Alloc(); g_obj = (char*)group; g_log[0] = 0; void** table = *(void***)group;
    CHECK((((Any*)group)->*SlotOf(table, 0))(0) == group); EXPECT("ptr-14 group-0 "); *(void***)group = table; CHECK((((Any*)group)->*SlotOf(table, 0))(1) == group); EXPECT("ptr-14 group-0 delete ");
}

int main()
{
    Test();
    printf(g_fails ? "009002c9_TEST FAIL\n" : "AUTO_TINY_009002c9_TEST PASS\n");
    return g_fails ? 1 : 0;
}
