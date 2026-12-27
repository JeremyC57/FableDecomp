// Behaviour test for 0x007A62D0: CTCForcePushPower's deleting destructor -- the destructor, then the memory when bit 0 of the flags is set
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
#define FABLE_RETAIL_CSPECIALABILITIESFORCEPUSHDEF
#include "engine/CThingCreatureBase.h"
#include "engine/EHeroAbility.h"
#include "engine/CTCInventoryAbilities.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CSpecialAbilitiesForcePushDef.h"
#include "engine/CTCForcePushPower.h"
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
static char g_want[4096]; static void Want(const char* what, int offset) { if (offset < 0) strcat(g_want, what); else sprintf(g_want + strlen(g_want), "%s%x ", what, offset); }   // the expected notes
static void CheckWant(int line) { if (strcmp(g_log, g_want)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", line, g_log, g_want); } g_log[0] = g_want[0] = 0; }
class Item { public: Item(long count) : Count(count) { } virtual void Unused() { CHECK(false); } virtual void Delete() const { CHECK(Count == 0); strcat(g_log, "Delete "); } long Count; };   // a counted object: count at +4, Delete in slot 1
static int g_level, g_asked, g_get;                                                // the level that the inventory gives; the ability that it was asked for
static char g_manager[16], g_inventory[16];
// Stand-ins.
template<> bool CDefinitionManager::GetDef<CSpecialAbilitiesForcePushDef>(long index, CDefPointer<const CSpecialAbilitiesForcePushDef>* def) const { CHECK((char*)this == g_manager && index == 4711 && *(void**)def == 0); Log("def", def); *(void**)def = (void*)0; return true; }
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
void CTCBase::BulletTimeFrameUpdate() { Log("CTCBase::BulletTimeFrameUpdate", this); }
long CMainGameComponent::ConstantFPS = 30;
void CTCBase::ConstructFromParams(CTCParamsBase const &) { Log("CTCBase::ConstructFromParams", this); }
void CTCBase::Copy(CTCBase const &) { Log("CTCBase::Copy", this); }
void CTCBase::DrawPreparePrimitivesForRendering(CEnginePrimitivePrepareInfo const &) { Log("CTCBase::DrawPreparePrimitivesForRendering", this); }
void CTCBase::FrameUpdate() { Log("CTCBase::FrameUpdate", this); }
void CTCForcePushPower::FrameUpdate() { Log("CTCForcePushPower::FrameUpdate", this); }
CGameDefinitionManager& __fastcall CGameDefinitionManager::Get() { ++g_get; return *(CGameDefinitionManager*)g_manager; }
long CTCInventoryAbilities::GetAbilityLevel(EHeroAbility ability) const { CHECK((char*)this == g_inventory); g_asked = ability; return g_level; }
CCharString CTCForcePushPower::GetClassTypeName() const { Log("CTCForcePushPower::GetClassTypeName", this); return *(const CCharString*)g_blob; }
long CDefinitionManager::GetGlobalIndexFromClassIndex(const CCharString&, long index) const { CHECK((char*)this == g_manager && index == 1); strcat(g_log, "index "); return 4711; }
ETCInterfaceType CTCForcePushPower::GetInterfaceType() const { Log("CTCForcePushPower::GetInterfaceType", this); return (ETCInterfaceType)0; }
void CTCBase::GlobalUpdate(bool) { Log("CTCBase::GlobalUpdate", this); }
void CTCBase::HandleMessage(NTCMessages::CMessageBase const &) { Log("CTCBase::HandleMessage", this); }
bool CTCBase::HasFrameUpdate() const { Log("CTCBase::HasFrameUpdate", this); return false; }
bool CTCForcePushPower::HasFrameUpdate() const { Log("CTCForcePushPower::HasFrameUpdate", this); return false; }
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
void CTCForcePushPower::OnKill() { Log("CTCForcePushPower::OnKill", this); }
void CTCBase::OnLevelUnload() { Log("CTCBase::OnLevelUnload", this); }
void CTCBase::OnRemove() { Log("CTCBase::OnRemove", this); }
void CTCForcePushPower::OnRemove() { Log("CTCForcePushPower::OnRemove", this); }
void CTCBase::OnSerialise(CPersistContext &, bool) { Log("CTCBase::OnSerialise", this); }
void CTCBase::OnSetInLimbo(bool) { Log("CTCBase::OnSetInLimbo", this); }
void CTCBase::RenderUpdate(float) { Log("CTCBase::RenderUpdate", this); }
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { PData = (CBaseObjectPointer*)item; Log("set", this); }
bool CTCBase::Validate(CCharString &) const { Log("CTCBase::Validate", this); return false; }

static void Test()
{
    for (int count = 0; count < 3; ++count) for (int flag = 0; flag < 3; ++flag) {             // no definition, the last reference, one of two; the destructor, the deleting destructor
        Item def(count); char* memory = Memory(0); if (count) At<void*>(memory, 0xC) = &def;
        if (flag == 0) { g_table = 0; ((CTCForcePushPower*)memory)->CTCForcePushPower::~CTCForcePushPower(); } else { *(void***)memory = g_table; CHECK((((Any*)memory)->*SlotOf(g_table, 0))(flag - 1) == memory); }
        strcat(g_want, "ptr-14 "); if (count == 1) strcat(g_want, "Delete "); strcat(g_want, "base-0 "); if (flag == 2) strcat(g_want, "delete "); CheckWant(__LINE__);
        CHECK(At<void*>(memory, 0xC) == 0 && (count == 0 || def.Count == count - 1));
    }
}

int main()
{
    Test();
    printf(g_fails ? "007a62d0_TEST FAIL\n" : "007a62d0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
