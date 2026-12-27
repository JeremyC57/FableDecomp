// Behaviour test for 0x00750980: CTCChest's deleting destructor -- the destructor, then the memory when bit 0 of the flags is set
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_VT_CTCCONTAINER
#define FABLE_RETAIL_VT_CTCCONTAINERREWARDHERO
#define FABLE_RETAIL_VT_CTCCHEST
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHING_CUTSCENEPAUSE
#include "engine/CThing.h"
#include "engine/ThingAlive.h"
#include "engine/ECutsceneBehaviour.h"
#include "engine/CTCChest.h"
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
static char g_other[0x400];                                                        // the thing behind a pointer; bit 0 of +0x91 says that it is dead
static char g_want[4096]; static void Want(const char* what, int offset) { if (offset < 0) strcat(g_want, what); else sprintf(g_want + strlen(g_want), "%s%x ", what, offset); }   // the expected notes
static void CheckWant(int line) { if (strcmp(g_log, g_want)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", line, g_log, g_want); } g_log[0] = g_want[0] = 0; }
#include <malloc.h>
// The C library's free, replaced for this program: it notes the block and leaves the memory alone, so the test never asks anything of a block that is gone.
static void* g_freed[0x1000]; static int g_frees;
extern "C" void __cdecl free(void* block) { if (block && g_frees < 0x1000) g_freed[g_frees++] = block; }
static int Freed(void* block) { CHECK(g_frees < 0x1000); int times = 0; for (int i = 0; i < g_frees; ++i) times += g_freed[i] == block; return times; }      // how often was this block freed?
static void Items(char* memory, int count) { char* items = count ? (char*)malloc(8 * count) : 0; if (count) memset(items, 0, 8 * count); At<char*>(memory, 0xC) = items; At<char*>(memory, 0x10) = At<char*>(memory, 0x14) = items + 8 * count; }     // the list of items: number and name
// Stand-ins.
CBaseClass::CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { }
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData((CBaseObjectPointer*)0x55) { Log("ptr+", this); }
CCharString::CCharString(const CCharString&) { *(void**)this = 0; }
CCharString::CCharString(const char* text, long length) { CHECK(length == -1); PStringData = 0; sprintf(g_log + strlen(g_log), "%s ", text); }
CTCBase::CTCBase(CThing& thing) : ParentThing(&thing), ToBeRemoved(false), IsInGlobalUpdateTCs(false) { CHECK((char*)&thing == g_thing); Log("base+", this); }
CTCContainer::CTCContainer(CThing& thing) : CTCBase(thing) { }
CTCContainerRewardHero::CTCContainerRewardHero(CThing& thing) : CTCContainer(thing) { g_log[0] = 0; Log("reward+", this); At<unsigned char>(this, 0x18) = At<unsigned char>(this, 0x19) = 0x77; }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Seen("ptr-", this); }
CCharString::~CCharString() { Seen("text-", this); }
CTCBase::~CTCBase() { Log("base-", this); }
void CTCBase::BulletTimeFrameUpdate() { Log("CTCBase::BulletTimeFrameUpdate", this); }
void CTCChest::BulletTimeFrameUpdate() { Log("CTCChest::BulletTimeFrameUpdate", this); }
void CTCBase::ConstructFromParams(CTCParamsBase const &) { Log("CTCBase::ConstructFromParams", this); }
void CTCBase::Copy(CTCBase const &) { Log("CTCBase::Copy", this); }
void CTCBase::DrawPreparePrimitivesForRendering(CEnginePrimitivePrepareInfo const &) { Log("CTCBase::DrawPreparePrimitivesForRendering", this); }
void CTCBase::FrameUpdate() { Log("CTCBase::FrameUpdate", this); }
void CTCChest::FrameUpdate() { Log("CTCChest::FrameUpdate", this); }
CCharString CTCChest::GetClassTypeName() const { Log("CTCChest::GetClassTypeName", this); return *(const CCharString*)g_blob; }
CCharString CTCContainerRewardHero::GetClassTypeName() const { Log("CTCContainerRewardHero::GetClassTypeName", this); return *(const CCharString*)g_blob; }
ETCInterfaceType CTCContainer::GetInterfaceType() const { Log("CTCContainer::GetInterfaceType", this); return (ETCInterfaceType)0; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return (CBaseObject*)PData; }                      // the thing itself stands in for its counted pointer
void CTCBase::GlobalUpdate(bool) { Log("CTCBase::GlobalUpdate", this); }
void CTCBase::HandleMessage(NTCMessages::CMessageBase const &) { Log("CTCBase::HandleMessage", this); }
bool CTCBase::HasFrameUpdate() const { Log("CTCBase::HasFrameUpdate", this); return false; }
bool CTCChest::HasFrameUpdate() const { Log("CTCChest::HasFrameUpdate", this); return false; }
void CTCBase::InitialActivate() { Log("CTCBase::InitialActivate", this); }
bool CTCBase::IsComponentSerialisable() const { Log("CTCBase::IsComponentSerialisable", this); return false; }
bool CTCChest::IsComponentSerialisable() const { Log("CTCChest::IsComponentSerialisable", this); return false; }
bool CTCContainer::IsComponentSerialisable() const { Log("CTCContainer::IsComponentSerialisable", this); return false; }
bool CTCBase::IsCopyable() const { Log("CTCBase::IsCopyable", this); return false; }
bool CTCBase::IsDriver() const { Log("CTCBase::IsDriver", this); return false; }
bool CTCBase::IsFreeForDeletion() const { Log("CTCBase::IsFreeForDeletion", this); return false; }
bool CTCBase::IsSerialisableForHeroState() const { Log("CTCBase::IsSerialisableForHeroState", this); return false; }
bool CTCBase::IsSerialiseCreatable() const { Log("CTCBase::IsSerialiseCreatable", this); return false; }
void CThing::Kill(bool immediately) { CHECK(immediately && (char*)this == g_other); if (!g_table) g_table = *(void***)g_obj; strcat(g_log, "Kill "); }
void CTCBase::OnCreate() { Log("CTCBase::OnCreate", this); }
void CTCChest::OnCreate() { Log("CTCChest::OnCreate", this); }
void CTCBase::OnDie() { Log("CTCBase::OnDie", this); }
void CTCContainerRewardHero::OnDie() { Log("CTCContainerRewardHero::OnDie", this); }
void CTCBase::OnInitialActivate() { Log("CTCBase::OnInitialActivate", this); }
void CTCChest::OnInitialActivate() { Log("CTCChest::OnInitialActivate", this); }
void CTCBase::OnKill() { Log("CTCBase::OnKill", this); }
void CTCBase::OnLevelUnload() { Log("CTCBase::OnLevelUnload", this); }
void CTCBase::OnRemove() { Log("CTCBase::OnRemove", this); }
void CTCBase::OnSerialise(CPersistContext &, bool) { Log("CTCBase::OnSerialise", this); }
void CTCChest::OnSerialise(CPersistContext &, bool) { Log("CTCChest::OnSerialise", this); }
void CTCContainer::OnSerialise(CPersistContext &, bool) { Log("CTCContainer::OnSerialise", this); }
void CTCContainerRewardHero::OnSerialise(CPersistContext &, bool) { Log("CTCContainerRewardHero::OnSerialise", this); }
void CTCBase::OnSetInLimbo(bool) { Log("CTCBase::OnSetInLimbo", this); }
void CTCBase::RenderUpdate(float) { Log("CTCBase::RenderUpdate", this); }
void CThing::SetCutscenePauseBehaviour(ECutsceneBehaviour behaviour) { CHECK((char*)this == g_thing); sprintf(g_log + strlen(g_log), "pause%d ", (int)behaviour); }
bool CTCBase::Validate(CCharString &) const { Log("CTCBase::Validate", this); return false; }

static void Test()
{
    for (int run = 0; run < 27; ++run) {                                          // no particle, a living one, a dead one; zero, one and three items; the destructor by itself, then the deleting destructor
        int other = run % 3, count = run / 3 % 3 == 2 ? 3 : run / 3 % 3, flag = run / 9; char* memory = Memory(0); At<void*>(memory, 0x35) = other ? g_other : 0; At<unsigned char>(g_other, 0x91) = other == 2 ? 0xFF : 0xFE; Items(memory, count); void* items = At<void*>(memory, 0xC);
        if (run == 0) g_table = 0; if (flag == 0) ((CTCChest*)memory)->CTCChest::~CTCChest(); else { *(void***)memory = g_table; CHECK((((Any*)memory)->*SlotOf(g_table, 0))(flag - 1) == memory); }
        if (other == 1) strcat(g_want, "Kill "); strcat(g_want, "ptr-31 "); for (int i = 0; i < count; ++i) strcat(g_want, "text-- "); strcat(g_want, "base-0 "); if (flag == 2) strcat(g_want, "delete "); CheckWant(__LINE__); CHECK(!count || Freed(items) == 1);
    }
}

int main()
{
    Test();
    printf(g_fails ? "00750980_TEST FAIL\n" : "CLandscapeBackgroundPatch_00750980_TEST PASS\n");
    return g_fails ? 1 : 0;
}
