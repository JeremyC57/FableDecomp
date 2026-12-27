// Behaviour test for 0x00DCC140 CQ_OrchardFarmRaidScript::Init: runs the row's own function from the row's object. Every call in its order, what it writes, and that every owner and string is given back.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdarg>
#include <new>
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CWIDESTRING
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CSpawnedFuncBase.h"
// The script and the entity as far as their names go; the row's object has the function
namespace NScript {
class CQ_OrchardFarmRaidScript { public: virtual void Init(); };
}
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
static void Unexpected(int line) { std::printf("unexpected call, line %d\n", line); std::exit(1); }
#define STUB { Unexpected(__LINE__); }
#define STUBR(x) { Unexpected(__LINE__); return x; }
static char g_log[200][160]; static int g_lines = 0;
static void Log(const char* format, ...) { va_list v; va_start(v, format); if (g_lines == 200) Unexpected(__LINE__); _vsnprintf(g_log[g_lines++], 159, format, v); va_end(v); }
// Memory: every block is counted, and a scene can go without
static int g_blocks, g_noMemory;
void* __cdecl operator new(unsigned int size) { if (g_noMemory) return 0; ++g_blocks; return std::malloc(size); }
void __cdecl operator delete(void* block) { if (block) { --g_blocks; std::free(block); } }
// Strings: a cell whose first word is the text, as in the string data of the game
static int g_strings = 0; struct SCell { const char* Text; long Rest[6]; };
static const void* Str(const char* text) { static SCell cells[64]; static char texts[64][90]; int n = 0; while (cells[n].Text && std::strcmp(cells[n].Text, text)) ++n; if (n == 63) Unexpected(__LINE__); if (!cells[n].Text) { std::strcpy(texts[n], text); cells[n].Text = texts[n]; } return &cells[n]; }
static const char* Text(const CCharString& s) { return (*(const SCell* const*)&s)->Text; }
CCharString::CCharString(const char* text, long) { ++g_strings; *(const void**)this = Str(text); }
CCharString::~CCharString() { --g_strings; }
const CCharString& CCharString::operator=(const char* text) { *(const void**)this = Str(text); return *this; }
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
const CCharString& CScriptThing::GetName() const { Unexpected(__LINE__); return *(const CCharString*)0; }
CCharString CScriptThing::GetDefName() const { Unexpected(__LINE__); return GetDefName(); }
CCharString CScriptThing::GetDataString() const { Unexpected(__LINE__); return GetDataString(); }
void CScriptThing::SetDataString(const CCharString& a0) STUB
C3DVector CScriptThing::GetFocalPos() const { Unexpected(__LINE__); return GetFocalPos(); }
const C3DVector& CScriptThing::GetPos() const { Unexpected(__LINE__); return *(const C3DVector*)0; }
C3DVector CScriptThing::GetHomePos() const { Unexpected(__LINE__); return GetHomePos(); }
CCharString CScriptThing::GetCurrentMapName() const { Unexpected(__LINE__); return GetCurrentMapName(); }
CCharString CScriptThing::GetHomeMapName() const { Unexpected(__LINE__); return GetHomeMapName(); }
float CScriptThing::GetAngleXY() const STUBR(0)
CThing* CScriptThing::GetPThing() const STUBR(0)
FableNScriptUInt64 CScriptThing::GetPThingUniqueID() const { Unexpected(__LINE__); return GetPThingUniqueID(); }
EAIStateGroupType CScriptThing::GetCurrentStateGroupType() const { Unexpected(__LINE__); return GetCurrentStateGroupType(); }
EScriptAIPriority CScriptThing::GetCurrentScriptPriority() const { Unexpected(__LINE__); return GetCurrentScriptPriority(); }
bool CScriptThing::IsSneaking() const STUBR(0)
bool CScriptThing::IsAwareOfHero() const STUBR(0)
bool CScriptThing::MsgIsTriggeredBy(const CCharString& a0) const STUBR(0)
bool CScriptThing::MsgIsKilledBy(const CCharString& a0) const STUBR(0)
CScriptThing CScriptThing::MsgWhoKilledMe() const { Unexpected(__LINE__); return MsgWhoKilledMe(); }
bool CScriptThing::MsgIsUsedBy(const CCharString& a0) const STUBR(0)
bool CScriptThing::MsgIsHitBy(const CCharString& a0) const STUBR(0)
bool CScriptThing::MsgIsHitByWithFlourish(const CCharString& a0) const STUBR(0)
bool CScriptThing::MsgIsHitByWithDecapitate(const CCharString& a0) const STUBR(0)
bool CScriptThing::MsgIsHitByWithWeapon(const CCharString& a0, const CCharString& a1) const STUBR(0)
bool CScriptThing::MsgIsHitByWithProjectileWeapon(const CCharString& a0, float& a1) const STUBR(0)
CScriptThing CScriptThing::MsgWhoHitMe() const { Unexpected(__LINE__); return MsgWhoHitMe(); }
bool CScriptThing::MsgIsTalkedToBy(const CCharString& a0) const STUBR(0)
CScriptThing CScriptThing::MsgWhoTalkedToMe() const { Unexpected(__LINE__); return MsgWhoTalkedToMe(); }
bool CScriptThing::MsgExpressionPerformedTo(CCharString& a0) const STUBR(0)
CScriptThing CScriptThing::MsgWhoExpressedToMe() const { Unexpected(__LINE__); return MsgWhoExpressedToMe(); }
long CScriptThing::MsgHowLongWasExpressionPerformed() const STUBR(0)
bool CScriptThing::MsgIsKnockedOutBy(const CCharString& a0) const STUBR(0)
CScriptThing CScriptThing::MsgWhoKnockedMeOut() const { Unexpected(__LINE__); return MsgWhoKnockedMeOut(); }
bool CScriptThing::MsgReceivedMoney(long& a0) const STUBR(0)
bool CScriptThing::MsgIsPresentedWithItem(CCharString& a0) const STUBR(0)
bool CScriptThing::MsgReceivedInventoryItem() const STUBR(0)
bool CScriptThing::MsgPerformedSpecialAbility(EHeroAbility a0) const STUBR(0)
bool CScriptThing::MsgPerformedAnySpecialAbility() const STUBR(0)
bool CScriptThing::MsgPerformedAnyAggressiveSpecialAbility() const STUBR(0)
bool CScriptThing::MsgPerformedAnyNonAggressiveSpecialAbility() const STUBR(0)
bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility a0, const CCharString& a1) const STUBR(0)
bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString& a0) const STUBR(0)
bool CScriptThing::MsgIsHitByAnyAggressiveSpecialAbilityFrom(const CCharString& a0) const STUBR(0)
bool CScriptThing::MsgIsHitByAnyNonAggressiveSpecialAbilityFrom(const CCharString& a0) const STUBR(0)
bool CScriptThing::MsgOpenedChest() const STUBR(0)
bool CScriptThing::MsgHitEnemyWithMeleeWeapon() const STUBR(0)
bool CScriptThing::MsgHitFriendWithMeleeWeapon() const STUBR(0)
bool CScriptThing::MsgHitEnemyWithRangedWeapon() const STUBR(0)
bool CScriptThing::MsgHitFriendWithRangedWeapon() const STUBR(0)
bool CScriptThing::MsgHitEnemyWithBareHands() const STUBR(0)
bool CScriptThing::MsgHitFriendWithBareHands() const STUBR(0)
bool CScriptThing::MsgAttackedWithMeleeWeaponWithoutHittingAnything() const STUBR(0)
bool CScriptThing::MsgAttackedWithBareHandsWithoutHittingAnything() const STUBR(0)
bool CScriptThing::MsgTalkedToAnyone() const STUBR(0)
bool CScriptThing::MsgGetThingsKilled(std::vector<unsigned long,std::allocator<unsigned long> >& a0) const STUBR(0)
bool CScriptThing::MsgPerformedFlourish() const STUBR(0)
bool CScriptThing::MsgPerformedSuccessfulFlourish() const STUBR(0)
bool CScriptThing::MsgOnMoralityChanged(long& a0) const STUBR(0)
bool CScriptThing::MsgOnCutSceneAnimEvent(CCharString& a0) const STUBR(0)
bool CScriptThing::MsgIsKicked() const STUBR(0)
bool CScriptThing::IsUnconscious() const STUBR(0)
bool CScriptThing::IsUsable() const STUBR(0)
bool CScriptThing::IsBeingCarriedBy(const CCharString& a0) const STUBR(0)
bool CScriptThing::IsOpenDoor() const STUBR(0)
bool CScriptThing::IsSummonedCreature() const STUBR(0)
void CScriptThing::SetAsUsable(bool a0) STUB
void CScriptThing::SetFriendsWithEverythingFlag(bool a0) STUB
bool CScriptThing::GetActivationTriggerStatus() const STUBR(0)
void CScriptThing::SetActivationTriggerStatus(bool a0) STUB
void CScriptThing::SetToKillOnLevelUnload(bool a0) STUB
void CScriptThing::UpdateThingAttachment() STUB
void CScriptThing::IncrementScriptCounter() STUB
void CScriptThing::DecrementScriptCounter() STUB
long CScriptThing::GetScriptCounter() STUBR(0)
bool CScriptThing::IsAlive() const STUBR(0)
bool CScriptThing::IsDead() const STUBR(0)
bool CScriptThing::IsNull() const STUBR(0)
bool CScriptThing::IsEqualTo(const CScriptThing& a0) const STUBR(0)

CScriptThing::CScriptThing(const CScriptThing& other) : PImp(other.PImp) { *(const void**)this = *(const void* const*)&other; }
// Script objects: class table, the object behind (its own table and its name), and the count of owners
static long g_owners[3]; static void* g_thingSlots[90]; static void* g_implSlots[90]; struct SImpl { void** Table; const char* Name; };
static SImpl* Impl(const char* name) { static SImpl all[16]; static char names[16][40]; int n = 0; while (all[n].Name && std::strcmp(all[n].Name, name)) ++n; if (n == 15) Unexpected(__LINE__); if (!all[n].Name) { all[n].Table = g_implSlots; std::strcpy(names[n], name); all[n].Name = names[n]; } return &all[n]; }
static void* Make(void** thing, const char* name) { thing[0] = g_thingSlots; thing[1] = Impl(name); thing[2] = g_owners; return thing; }
static void* Give(void** thing, const char* name) { ++g_owners[0]; return Make(thing, name); }                          // by value: one owner more
static const char* Name(const CScriptThing& thing) { const SImpl* i = ((const SImpl* const*)&thing)[1]; return i ? i->Name : "nobody"; }
static void* g_hero[3]; static void* Hero() { return Make(g_hero, "hero"); }
static void* g_slots[920]; static void* g_game[1] = { g_slots }; static unsigned long g_entity[0x20], g_script[0x100], g_entityWas[0x20], g_scriptWas[0x100];
static int g_threads, g_asked, g_stopAt, g_stopFrame, g_frame, g_scene, g_lamp, g_talking, g_conversations; static float g_health; static const char* g_yes;
static bool Is(const CCharString& a) { return g_yes && !std::strcmp(g_yes, Text(a)); }
static void __fastcall Never() { Unexpected(__LINE__); }
// The script and the entity: bytes that the function has written, against the last look
static bool g_watch = true;
static void Look()
{
    if (!g_watch) return;
    for (int i = 0; i < 0x400; ++i) if (((unsigned char*)g_script)[i] != ((unsigned char*)g_scriptWas)[i]) Log("script +%x = %d", i, ((unsigned char*)g_script)[i]);
    for (int j = 0; j < 0x80; ++j) if (((unsigned char*)g_entity)[j] != ((unsigned char*)g_entityWas)[j]) Log("entity +%x = %d", j, ((unsigned char*)g_entity)[j]);
    std::memcpy(g_scriptWas, g_script, sizeof(g_script)); std::memcpy(g_entityWas, g_entity, sizeof(g_entity));
}
static void Set(int at, int value) { ((unsigned char*)g_script)[at] = ((unsigned char*)g_scriptWas)[at] = (unsigned char)value; }
static bool Ends(const void* self, const void* owner) { CHECK(self == owner); Look(); ++g_asked; return g_asked == g_stopAt || (g_stopFrame && g_frame >= g_stopFrame); }
CGameScriptInterfaceBase* pDSTGame = (CGameScriptInterfaceBase*)g_game; static unsigned char g_master[0x200];
const CWideString& CWideString::operator=(const wchar_t* text) { char s[90]; int n = 0; while (text[n] && n < 89) { s[n] = (char)text[n]; ++n; } s[n] = 0; Log("reason %d %s", (int)((unsigned long*)this - g_script - 0x68 / 4), s); return *this; }
// The script and the master data afterwards; the objects and pointers in it are checked here
static void Fields()
{
    CHECK(g_script[0xc8 / 4] == (unsigned long)(g_script + 0xcc / 4) && g_script[0x108 / 4] == (unsigned long)(g_script + 0x8c / 4));                          // the two teams
    CHECK(!g_script[0xc0 / 4] && !g_script[0xc4 / 4] && !g_script[0x100 / 4] && !g_script[0x104 / 4]); Log("text code %s", g_script[0x84 / 4] ? Text(*(const CCharString*)(g_script + 0x84 / 4)) : "none");
    static const int skip[5] = { 0x84, 0xc8, 0x108, 0xbc, 0xfc }; for (int i = 0; i < 5; ++i) std::memcpy(g_scriptWas + skip[i] / 4, g_script + skip[i] / 4, i < 3 ? 4 : 12);
    g_watch = true; Look(); for (int k = 0; k < 0x200; ++k) if (g_master[k] != 0x7f) Log("master +%x = %d", k, g_master[k]);
}
CASuspendableProcess::CASuspendableProcess(bool, long, float) : StopRunning(false) { }
CASuspendableProcess::~CASuspendableProcess() { }
void CASuspendableProcess::SuspendableProcess() STUB
CSuspendableProcessMicrothread::CSuspendableProcessMicrothread(bool a, long b, float c) : CASuspendableProcess(a, b, c) { }
CSuspendableProcessMicrothread::~CSuspendableProcessMicrothread() { }
void CSuspendableProcessMicrothread::RunSuspendableProcess() STUB
bool CSuspendableProcessMicrothread::SuspendSuspendableProcess() STUBR(false)
void CSuspendableProcessMicrothread::Restart() STUB
void CSpawnedFuncBase::OnPredicateFail() STUB
void CSpawnedFuncBase::OnInterrupted() STUB
CSpawnedFuncBase::CSpawnedFuncBase(const CCharString& name, unsigned long id) : CSuspendableProcessMicrothread(true, 0x40, 0.1f), ID(id), Name(Text(name)), AssociatedRegionName("") { }
template <> CCountedPointer<const NScript::CPredicateBase>::~CCountedPointer() { }
// The game interface: a table of 920 functions, only the ones named here may be called
static void __fastcall SetTimer(void* self, int, long a, long b) { CHECK(self == g_game); Look(); Log("SetTimer %d %d", a, b);  }
static bool __fastcall IsQuestActive(void* self, int, const CCharString& a) { CHECK(self == g_game); Look(); Log("IsQuestActive %s = %d", Text(a), Is(a)); return Is(a); }
static void __fastcall AddQuestRegion(void* self, int, const CCharString& a, const CCharString& b) { CHECK(self == g_game); Look(); Log("AddQuestRegion %s %s", Text(a), Text(b));  }
static void __fastcall SetQuestCardObjective(void* self, int, const CCharString& a, const CCharString& b, const CCharString& c, const CCharString& d) { CHECK(self == g_game); Look(); Log("SetQuestCardObjective %s %s '%s' %s", Text(a), Text(b), Text(c), Text(d));  }
static void __fastcall MiniMapAllowRouteBetweenRegions(void* self, int, const CCharString& a, const CCharString& b, int c) { CHECK(self == g_game); Look(); Log("MiniMapAllowRouteBetweenRegions %s %s %d", Text(a), Text(b), c & 255);  }
static const char* const g_expected0[] = {   // good
    "IsQuestActive Q_OrchardFarmRaidGood = 1",
    "AddQuestRegion Q_OrchardFarmRaidGood OrchardFarm",
    "SetTimer 74 0",
    "reason 0 PROBLEM: Tell Ben problem with Orchard Farm fail reasons",
    "reason 1 TEXT_QST_051_FAILED_HERO_KILLED",
    "reason 2 TEXT_QST_051_FAILED_CRATES_STOLEN",
    "reason 3 TEXT_QST_051_FAILED_TEAM_KILLED",
    "IsQuestActive Q_OrchardFarmRaidEvil = 0",
    "IsQuestActive Q_OrchardFarmRaidGood = 1",
    "SetQuestCardObjective Q_OrchardFarmRaidGood TEXT_QUEST_PROTECT_FARM_OBJECTIVE_01 '' Greatwood",
    "MiniMapAllowRouteBetweenRegions OrchardFarm GreatwoodEntrance 0",
    "MiniMapAllowRouteBetweenRegions OrchardFarm GreatwoodLake 1",
    "text code TEXT_QST_052_",
    "script +48 = 0",
    "script +49 = 0",
    "script +4a = 0",
    "script +4b = 0",
    "script +50 = 0",
    "script +51 = 0",
    "script +52 = 0",
    "script +60 = 0",
    "script +64 = 0",
    "script +65 = 0",
    "script +66 = 0",
    "script +67 = 0",
    "script +78 = 0",
    "script +79 = 0",
    "script +7a = 0",
    "script +7b = 0",
    "script +7c = 0",
    "script +7d = 0",
    "script +7e = 0",
    "script +7f = 0",
    "script +88 = 0",
    "script +89 = 0",
    "script +8a = 0",
    "script +8b = 0",
    "master +109 = 0",
    "master +10a = 0",
    "master +118 = 0",
    "master +119 = 0",
    0
};
static const char* const g_expected1[] = {   // evil
    "IsQuestActive Q_OrchardFarmRaidGood = 0",
    "AddQuestRegion Q_OrchardFarmRaidEvil OrchardFarm",
    "SetTimer 74 0",
    "reason 0 PROBLEM: Tell Ben problem with Orchard Farm fail reasons",
    "reason 1 TEXT_QST_051_FAILED_HERO_KILLED",
    "reason 2 TEXT_QST_051_FAILED_CRATES_STOLEN",
    "reason 3 TEXT_QST_051_FAILED_TEAM_KILLED",
    "IsQuestActive Q_OrchardFarmRaidEvil = 1",
    "SetQuestCardObjective Q_OrchardFarmRaidEvil TEXT_QUEST_PROTECT_FARM_EVIL_OBJECTIVE_01 '' HeroGuildComplexInside",
    "MiniMapAllowRouteBetweenRegions OrchardFarm GreatwoodLake 0",
    "MiniMapAllowRouteBetweenRegions OrchardFarm GreatwoodEntrance 1",
    "text code TEXT_QST_051_",
    "script +48 = 0",
    "script +49 = 0",
    "script +4a = 0",
    "script +4b = 0",
    "script +50 = 0",
    "script +51 = 0",
    "script +52 = 0",
    "script +60 = 0",
    "script +64 = 0",
    "script +65 = 0",
    "script +66 = 0",
    "script +67 = 0",
    "script +78 = 1",
    "script +79 = 0",
    "script +7a = 0",
    "script +7b = 0",
    "script +7c = 0",
    "script +7d = 0",
    "script +7e = 0",
    "script +7f = 0",
    "script +88 = 0",
    "script +89 = 0",
    "script +8a = 0",
    "script +8b = 0",
    "master +109 = 0",
    "master +10a = 0",
    "master +118 = 0",
    "master +119 = 0",
    0
};
static const char* const g_expected2[] = {   // neither
    "IsQuestActive Q_OrchardFarmRaidGood = 0",
    "AddQuestRegion Q_OrchardFarmRaidEvil OrchardFarm",
    "SetTimer 74 0",
    "reason 0 PROBLEM: Tell Ben problem with Orchard Farm fail reasons",
    "reason 1 TEXT_QST_051_FAILED_HERO_KILLED",
    "reason 2 TEXT_QST_051_FAILED_CRATES_STOLEN",
    "reason 3 TEXT_QST_051_FAILED_TEAM_KILLED",
    "IsQuestActive Q_OrchardFarmRaidEvil = 0",
    "IsQuestActive Q_OrchardFarmRaidGood = 0",
    "text code none",
    "script +48 = 0",
    "script +49 = 0",
    "script +4a = 0",
    "script +4b = 0",
    "script +50 = 0",
    "script +51 = 0",
    "script +52 = 0",
    "script +60 = 0",
    "script +64 = 0",
    "script +65 = 0",
    "script +66 = 0",
    "script +67 = 0",
    "script +7c = 0",
    "script +7d = 0",
    "script +7e = 0",
    "script +7f = 0",
    "script +88 = 0",
    "script +89 = 0",
    "script +8a = 0",
    "script +8b = 0",
    "master +109 = 0",
    "master +10a = 0",
    "master +118 = 0",
    "master +119 = 0",
    0
};
static void Reset(int scene)
{
    std::memset(g_entity, 0, sizeof(g_entity)); std::memset(g_script, 0, sizeof(g_script)); g_lines = g_strings = g_threads = g_asked = g_stopAt = g_stopFrame = g_frame = g_lamp = g_talking = g_conversations = g_blocks = g_noMemory = 0; g_health = 0.0f; g_yes = 0; g_owners[0] = 5; g_scene = scene;
    g_script[16] = (unsigned long)g_game; g_watch = false; std::memset((char*)g_script + 0x48, 0x7f, 0x0c); std::memset((char*)g_script + 0x60, 0x7f, 8); std::memset((char*)g_script + 0x78, 0x7f, 0x0c); std::memset((char*)g_script + 0x88, 0x7f, 4); g_script[0x4c / 4] = 74; std::memset(g_master, 0x7f, sizeof(g_master)); g_script[0x44 / 4] = (unsigned long)g_master; Make((void**)(g_script + 0xbc / 4), "crate 1"); Make((void**)(g_script + 0xfc / 4), "crate 2"); 
    switch (scene) {
    case 0: g_yes = "Q_OrchardFarmRaidGood"; break;
    case 1: g_yes = "Q_OrchardFarmRaidEvil"; break;
    case 2:  break;
    }
    std::memcpy(g_scriptWas, g_script, sizeof(g_script)); std::memcpy(g_entityWas, g_entity, sizeof(g_entity));
}
static void Gone() { CHECK(g_blocks == g_threads && g_strings == 2 * g_threads && g_owners[0] == 5); }      // what is left belongs to the threads
static void Run(int scene, const char* const* expected)
{
    static char all[200][160]; int lines = 0; while (expected[lines]) ++lines;
    Reset(scene); g_owners[0] = 7; ((NScript::CQ_OrchardFarmRaidScript*)g_script)->NScript::CQ_OrchardFarmRaidScript::Init(); Fields(); Look(); Gone(); int questions = g_asked;
    CHECK(g_lines == lines); bool same = g_lines == lines; for (int n = 0; n < g_lines && n < lines; ++n) if (std::strcmp(g_log[n], expected[n])) { ++g_failed; same = false; }
    if (!same) { for (int m = 0; m < g_lines; ++m) std::printf("LOG x|%s\n", g_log[m]); std::printf("LOG x|=\n"); }
    int whole = g_lines; std::memcpy(all, g_log, sizeof(all));
    for (int k = 1; k <= questions; ++k) {                                                                      // every way out
        Reset(scene); g_stopAt = k; g_owners[0] = 7; ((NScript::CQ_OrchardFarmRaidScript*)g_script)->NScript::CQ_OrchardFarmRaidScript::Init(); Fields(); Look(); CHECK(g_asked == k && g_lines <= whole); Gone();
        for (int j = 0; j < g_lines; ++j) CHECK(!std::strcmp(all[j], g_log[j]));
    }
}
int main()
{
    for (int i = 0; i < 920; ++i) g_slots[i] = (void*)Never; for (int j = 0; j < 90; ++j) g_thingSlots[j] = g_implSlots[j] = (void*)Never;
    g_slots[89] = (void*)SetTimer; g_slots[284] = (void*)IsQuestActive; g_slots[271] = (void*)AddQuestRegion; g_slots[296] = (void*)SetQuestCardObjective; g_slots[354] = (void*)MiniMapAllowRouteBetweenRegions;
    Run(0, g_expected0);
    Run(1, g_expected1);
    Run(2, g_expected2);
    std::printf(g_failed ? "00dcc140_TEST FAIL\n" : "00dcc140_TEST PASS\n");
    return g_failed != 0;
}
