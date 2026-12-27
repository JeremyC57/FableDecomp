// Behaviour test for 0x007C30E0: CTCDrainLife::CTCDrainLife(CThing& thing) -- the definition of the ability, the hero's level of it and the delay of the spell in frames
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CDRAINLIFEDEF_PASS22
#define FABLE_RETAIL_CTCDRAINLIFE_PASS22
#define FABLE_RETAIL_VT_CTCDRAINLIFE
#include "engine/CThingCreatureBase.h"
#include "engine/EHeroAbility.h"
#include "engine/CTCInventoryAbilities.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CTCDrainLife.h"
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
static char g_thing[0x400]; static void** g_table;                                 // a thing; the class table that the object had at the first call
static int g_pair[4];
static void Component(int type, void* component) { memset(g_thing + 0x20, 0, 0x24); if (component) *(unsigned long*)(g_thing + 0x20 + 4 * (type >> 5)) = 1UL << (type & 31); g_pair[0] = type; g_pair[1] = (int)component; At<void*>(g_thing, 0x44) = g_pair; At<void*>(g_thing, 0x48) = g_pair + 2; }   // CThing::UsingComponents and Components: one component or none
static void Seen(const char* what, const void* where) { if (!g_table) g_table = *(void***)g_obj; Log(what, where); }
static int g_level, g_asked, g_get;                                                // the level that the inventory gives; the ability that it was asked for
static char g_manager[16], g_inventory[16];
static char g_def[0x200];                                                          // the definition
// Stand-ins.
template<> bool CDefinitionManager::GetDef<CSpecialAbilitiesDrainLifeDef>(long index, CDefPointer<const CSpecialAbilitiesDrainLifeDef>* def) const { CHECK((char*)this == g_manager && index == 4711 && *(void**)def == 0); Log("def", def); *(void**)def = g_def; return true; }
CBaseClass::CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { }
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData((CBaseObjectPointer*)0x55) { Log("ptr+", this); }
CCharString::CCharString(const CCharString&) { *(void**)this = 0; }
CCharString::CCharString(const char* text, long length) { CHECK(length == -1); PStringData = 0; sprintf(g_log + strlen(g_log), "%s ", text); }
CTCBase::CTCBase(CThing& thing) : ParentThing(&thing), ToBeRemoved(false), IsInGlobalUpdateTCs(false) { CHECK((char*)&thing == g_thing); Log("base+", this); }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Seen("ptr-", this); }
CCharString::~CCharString() { Seen("text-", this); }
CTCBase::~CTCBase() { Log("base-", this); }
CTCDrainLife::~CTCDrainLife() { Log("CTCDrainLife::~CTCDrainLife", this); }
void CTCBase::BulletTimeFrameUpdate() { Log("CTCBase::BulletTimeFrameUpdate", this); }
long CMainGameComponent::ConstantFPS = 30;
void CTCBase::ConstructFromParams(CTCParamsBase const &) { Log("CTCBase::ConstructFromParams", this); }
void CTCBase::Copy(CTCBase const &) { Log("CTCBase::Copy", this); }
void CTCBase::DrawPreparePrimitivesForRendering(CEnginePrimitivePrepareInfo const &) { Log("CTCBase::DrawPreparePrimitivesForRendering", this); }
void CTCBase::FrameUpdate() { Log("CTCBase::FrameUpdate", this); }
void CTCDrainLife::FrameUpdate() { Log("CTCDrainLife::FrameUpdate", this); }
CGameDefinitionManager& __fastcall CGameDefinitionManager::Get() { ++g_get; return *(CGameDefinitionManager*)g_manager; }
long CTCInventoryAbilities::GetAbilityLevel(EHeroAbility ability) const { CHECK((char*)this == g_inventory); g_asked = ability; return g_level; }
CCharString CTCDrainLife::GetClassTypeName() const { Log("CTCDrainLife::GetClassTypeName", this); return *(const CCharString*)g_blob; }
long CDefinitionManager::GetGlobalIndexFromClassIndex(const CCharString&, long index) const { CHECK((char*)this == g_manager && index == 1); strcat(g_log, "index "); return 4711; }
ETCInterfaceType CTCDrainLife::GetInterfaceType() const { Log("CTCDrainLife::GetInterfaceType", this); return (ETCInterfaceType)0; }
void CTCBase::GlobalUpdate(bool) { Log("CTCBase::GlobalUpdate", this); }
void CTCBase::HandleMessage(NTCMessages::CMessageBase const &) { Log("CTCBase::HandleMessage", this); }
bool CTCBase::HasFrameUpdate() const { Log("CTCBase::HasFrameUpdate", this); return false; }
bool CTCDrainLife::HasFrameUpdate() const { Log("CTCDrainLife::HasFrameUpdate", this); return false; }
void CTCBase::InitialActivate() { Log("CTCBase::InitialActivate", this); }
bool CTCBase::IsComponentSerialisable() const { Log("CTCBase::IsComponentSerialisable", this); return false; }
bool CTCBase::IsCopyable() const { Log("CTCBase::IsCopyable", this); return false; }
bool CTCBase::IsDriver() const { Log("CTCBase::IsDriver", this); return false; }
bool CTCBase::IsFreeForDeletion() const { Log("CTCBase::IsFreeForDeletion", this); return false; }
bool CTCBase::IsSerialisableForHeroState() const { Log("CTCBase::IsSerialisableForHeroState", this); return false; }
bool CTCBase::IsSerialiseCreatable() const { Log("CTCBase::IsSerialiseCreatable", this); return false; }
void CTCBase::OnCreate() { Log("CTCBase::OnCreate", this); }
void CTCBase::OnDie() { Log("CTCBase::OnDie", this); }
void CTCBase::OnInitialActivate() { Log("CTCBase::OnInitialActivate", this); }
void CTCBase::OnKill() { Log("CTCBase::OnKill", this); }
void CTCDrainLife::OnKill() { Log("CTCDrainLife::OnKill", this); }
void CTCBase::OnLevelUnload() { Log("CTCBase::OnLevelUnload", this); }
void CTCBase::OnRemove() { Log("CTCBase::OnRemove", this); }
void CTCDrainLife::OnRemove() { Log("CTCDrainLife::OnRemove", this); }
void CTCBase::OnSerialise(CPersistContext &, bool) { Log("CTCBase::OnSerialise", this); }
void CTCBase::OnSetInLimbo(bool) { Log("CTCBase::OnSetInLimbo", this); }
void CTCBase::RenderUpdate(float) { Log("CTCBase::RenderUpdate", this); }
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { PData = (CBaseObjectPointer*)item; Log("set", this); }
bool CTCBase::Validate(CCharString &) const { Log("CTCBase::Validate", this); return false; }

static const Slot g_slots[] = {                       // class table 0x0126E284 of Fable.exe
    { 1, 2, "CTCBase::OnSerialise" },
    { 2, 0, "CTCDrainLife::OnRemove" },
    { 3, 1, "CTCBase::ConstructFromParams" },
    { 4, 0, "CTCBase::OnCreate" },
    { 5, 0, "CTCBase::InitialActivate" },
    { 6, 0, "CTCBase::OnInitialActivate" },
    { 7, 1, "CTCBase::RenderUpdate" },
    { 8, 0, "CTCDrainLife::HasFrameUpdate" },
    { 9, 0, "CTCDrainLife::FrameUpdate" },
    { 10, 0, "CTCBase::BulletTimeFrameUpdate" },
    { 11, 1, "CTCBase::DrawPreparePrimitivesForRendering" },
    { 12, 1, "CTCBase::Copy" },
    { 13, 0, "CTCBase::OnDie" },
    { 14, 0, "CTCDrainLife::OnKill" },
    { 15, 0, "CTCBase::OnLevelUnload" },
    { 16, 1, "CTCBase::OnSetInLimbo" },
    { 17, 1, "CTCBase::Validate" },
    { 18, 0, "CTCBase::IsFreeForDeletion" },
    { 19, 0, "CTCBase::IsSerialiseCreatable" },
    { 20, 0, "CTCBase::IsSerialisableForHeroState" },
    { 21, 0, "CTCDrainLife::GetInterfaceType" },
    { 22, 1, "CTCDrainLife::GetClassTypeName" },
    { 23, 0, "CTCBase::IsComponentSerialisable" },
    { 24, 0, "CTCBase::IsDriver" },
    { 25, 0, "CTCBase::IsCopyable" },
    { 26, 1, "CTCBase::GlobalUpdate" },
    { 27, 1, "CTCBase::HandleMessage" },
    { 0, 0, 0 } };
static void Test()
{
    At<float>(g_def, 0x6C) = 1.99f;                                               // 59.7 frames at 30 frames a second, cut to 59
    for (int run = 0; run < 3; ++run) {                                           // a thing without the inventory of abilities, then two levels
        Component(0x6F, run ? g_inventory : 0); g_level = run * 2; g_asked = g_get = 0; char* memory = Memory(0xAB); new (memory) CTCDrainLife(*(CThing*)g_thing);
        CHECK(strncmp(g_log, "base+0 ptr+14 set14 SPECIAL_ABILITIES_DRAIN_LIFE_DEF index text-- defc ", 71) == 0 && g_get == 2); if (g_fails) printf("ran %s\n", g_log);
        CHECK(g_asked == (run ? 6 : 0) && At<int>(memory, 0x10) == run * 2 && At<int>(memory, 0x2C) == 59 && At<void*>(memory, 0xC) == g_def && At<int>(memory, 0x18) == 0);
        CHECK(At<int>(memory, 0x1C) == 0 && At<int>(memory, 0x20) == 0 && At<int>(memory, 0x24) == 0 && At<unsigned char>(memory, 0x28) == 1 && At<unsigned char>(memory, 0x29) == 0xAB);
        if (run == 0) CheckTable(memory, g_slots);
    }
}

int main()
{
    Test();
    printf(g_fails ? "007c30e0_TEST FAIL\n" : "007c30e0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
