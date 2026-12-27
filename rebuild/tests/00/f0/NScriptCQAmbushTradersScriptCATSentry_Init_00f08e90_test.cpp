// Behaviour test for 0x00F08E90 CAT_Sentry::Init: runs the row's own function: every call of the game interface in its order, the members it writes, and each thread it starts, run through the class table in the row's object.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdarg>
#include <new>
#include "engine/C3DVector.h"
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CSpawnedFunc1.h"
#include "engine/fable_script_def_global.h"
// The script and the entity as far as their names go; the row's object has the function
namespace NScript {
struct Access;
class CQ_AmbushTradersScript { public: void WatchForEnemyDeath(CScriptThing thing); void WatchForHeroAttackOnSentry(CScriptThing thing); class CAT_Sentry { friend struct Access; virtual void Init(); }; };
struct Access { static void Run(void* entity) { ((CQ_AmbushTradersScript::CAT_Sentry*)entity)->CQ_AmbushTradersScript::CAT_Sentry::Init(); } };
}
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
static void Unexpected(int line) { std::printf("unexpected call, line %d\n", line); std::exit(1); }
#define STUB { Unexpected(__LINE__); }
#define STUBR(x) { Unexpected(__LINE__); return x; }
static char g_log[60][160]; static int g_lines = 0;
static void Log(const char* format, ...) { va_list v; va_start(v, format); if (g_lines == 60) Unexpected(__LINE__); _vsnprintf(g_log[g_lines++], 159, format, v); va_end(v); }
// Strings: a cell whose first word is the text, as in the string data of the game
static int g_strings = 0; struct SCell { const char* Text; long Rest[6]; };
static const void* Str(const char* text) { static SCell cells[64]; static char texts[64][60]; int n = 0; while (cells[n].Text && std::strcmp(cells[n].Text, text)) ++n; if (n == 63) Unexpected(__LINE__); if (!cells[n].Text) { std::strcpy(texts[n], text); cells[n].Text = texts[n]; } return &cells[n]; }
static const char* Text(const CCharString& s) { return (*(const SCell* const*)&s)->Text; }
CCharString::CCharString(const char* text, long) { ++g_strings; *(const void**)this = Str(text); }
CCharString::~CCharString() { --g_strings; }
CCharString FABLE_FASTCALL operator+(const CCharString& left, const CCharString& right) { char s[60]; std::strcpy(s, Text(left)); std::strcat(s, Text(right)); return CCharString(s); }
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

// The game interface: a table of 920 functions, only the ones named here may be called
static void __fastcall Never() { Unexpected(__LINE__); }
static void* g_slots[920]; static void* g_game[1] = { g_slots };
// Script objects: the second word is the name, the third counts the owners
static long g_owners[3]; static void* g_thingSlots[90]; static void* g_hero[3];
static void* Make(void** thing, const char* name) { thing[0] = g_thingSlots; thing[1] = (void*)name; thing[2] = g_owners; return thing; }
static const char* Name(const CScriptThing& thing) { return ((const char* const*)&thing)[1]; }
static const char* At(const C3DVector& at) { return ((const char* const*)&at)[1]; }
static const char* g_dataString; static const char* g_defName;
static void* __fastcall ThingGetPos(void* self, int) { return self; }                       // the object stands for its place: At reads the name
static void* __fastcall ThingGetDefName(void* self, int, void** out) { CHECK(!std::strcmp(((const char**)self)[1], "me")); ++g_strings; *(const void**)out = Str(g_defName); return out; }
static void* __fastcall ThingGetDataString(void* self, int, void** out) { CHECK(!std::strcmp(((const char**)self)[1], "me")); ++g_strings; *(const void**)out = Str(g_dataString); return out; }
static bool __fastcall ThingIsAlive(void* self, int) { return std::strcmp(((const char**)self)[1], "bandit 2") != 0; }
static unsigned long g_entity[0x20], g_parent[0x100]; static void* g_bandits[9]; static int g_threads, g_asked, g_stopAt;
static void Bandits(int n) { static const char* const names[3] = { "bandit 1", "bandit 2", "bandit 3" }; for (int i = 0; i < n; ++i) Make(g_bandits + 3 * i, names[i]); g_parent[0xa8 / 4] = (unsigned long)g_bandits; g_parent[0xac / 4] = (unsigned long)(g_bandits + 3 * n); }
CDefPointer<const CScriptDef> pGlobalScriptDef;
static unsigned char g_def[0x1000];
static void __fastcall SetWanderCentrePoint(void* self, int, CScriptThing a0, C3DVector a1) { CHECK(self == g_game); Log("SetWanderCentrePoint %s %s", Name(a0), At(a1)); }
static void __fastcall SetWanderMinDistance(void* self, int, CScriptThing a0, float a1) { CHECK(self == g_game); Log("SetWanderMinDistance %s %g", Name(a0), a1); }
static void __fastcall SetWanderMaxDistance(void* self, int, CScriptThing a0, float a1) { CHECK(self == g_game); Log("SetWanderMaxDistance %s %g", Name(a0), a1); }
static void __fastcall SetScriptingStateGroup(void* self, int, CScriptThing a0, int a1) { CHECK(self == g_game); Log("SetScriptingStateGroup %s %d", Name(a0), a1); }
static void __fastcall EntitySetThingAsEnemyOfThing(void* self, int, const CScriptThing& a0, const CScriptThing& a1) { CHECK(self == g_game); Log("EntitySetThingAsEnemyOfThing %s %s", Name(a0), Name(a1)); }
static void* __fastcall GetHero(void* self, int) { CHECK(self == g_game); return Make(g_hero, "hero"); }
void NScript::CQ_AmbushTradersScript::WatchForEnemyDeath(CScriptThing thing) { CHECK((void*)this == g_parent); Log("WatchForEnemyDeath %s", Name(thing)); }
void NScript::CQ_AmbushTradersScript::WatchForHeroAttackOnSentry(CScriptThing thing) { CHECK((void*)this == g_parent); Log("WatchForHeroAttackOnSentry %s", Name(thing)); }
bool CEntityScriptBase::IsActiveThreadTerminating() const { CHECK((void*)this == g_entity); return ++g_asked == g_stopAt; }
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
CSpawnedFuncBase::~CSpawnedFuncBase() { }
// A thread: function, script and object behind the shared part; it is run through slot 4 of its table
void CScriptBase::AddSpawnedFunction(CSpawnedFuncBase* thread, const CCharString& region)
{
    CHECK((void*)this == g_parent && g_owners[0] == 6 + g_threads); ++g_threads;             // one owner more for each thread
    CSpawnedFunc1<NScript::CQ_AmbushTradersScript, CScriptThing>* t = (CSpawnedFunc1<NScript::CQ_AmbushTradersScript, CScriptThing>*)thread;
    CHECK((void*)t->PClass == g_parent && !std::strcmp(Name(t->Par1), "me")); Log("spawn %s %d '%s'", Text(thread->Name), (int)thread->ID, Text(region));
    thread->SuspendableProcess(); CHECK(thread->StopRunning && g_owners[0] == 5 + g_threads);
}
static const char* const g_expected0[] = {   // three bandits, the second dead
    "SetWanderCentrePoint me me",
    "SetWanderMinDistance me 0",
    "SetWanderMaxDistance me 9.5",
    "SetScriptingStateGroup me 4",
    "EntitySetThingAsEnemyOfThing me hero",
    "EntitySetThingAsEnemyOfThing hero me",
    "EntitySetThingAsEnemyOfThing me bandit 1",
    "EntitySetThingAsEnemyOfThing bandit 1 me",
    "EntitySetThingAsEnemyOfThing me bandit 3",
    "EntitySetThingAsEnemyOfThing bandit 3 me",
    "spawn ParentClass.WatchForHeroAttackOnSentry 0 ''",
    "WatchForHeroAttackOnSentry me",
    "spawn ParentClass.WatchForEnemyDeath 0 ''",
    "WatchForEnemyDeath me",
    "+1c 00.cc.cc.cc",
    0
};
static void Word(int n)
{
    unsigned long v = g_entity[n]; const unsigned char* b = (const unsigned char*)&v; int left = 0; for (int i = 0; i < 4; ++i) left += b[i] == 0xcc;
    if (left == 4) Log("+%x left alone", 4 * n); else if (left) Log("+%x %02x.%02x.%02x.%02x", 4 * n, b[0], b[1], b[2], b[3]); else Log("+%x %d", 4 * n, (int)v);
}
static void Reset()
{
    std::memset(g_entity, 0xcc, sizeof(g_entity)); std::memset(g_parent, 0, sizeof(g_parent)); g_lines = g_strings = g_threads = g_asked = 0; g_stopAt = -1; g_owners[0] = 5; g_dataString = g_defName = "";
    g_entity[1] = (unsigned long)g_game; Make((void**)(g_entity + 2), "me"); g_entity[5] = (unsigned long)g_parent;
}
static void Run(int scene, const char* const* expected)
{
    int lines = 0; while (expected[lines]) ++lines;
    NScript::Access::Run(g_entity);
    CHECK(g_strings == 2 * g_threads && g_owners[0] == 5 + g_threads);                       // what is left belongs to the threads
    for (int w = 7; w < 8; ++w) Word(w);
    for (int k = 8; k < 0x20; ++k) CHECK(g_entity[k] == 0xcccccccc);
    CHECK(g_lines == lines); bool same = g_lines == lines; for (int n = 0; n < g_lines && n < lines; ++n) if (std::strcmp(g_log[n], expected[n])) { ++g_failed; same = false; }
    if (!same) { for (int m = 0; m < g_lines; ++m) std::printf("LOG x|%s\n", g_log[m]); std::printf("LOG x|=\n"); }
}
int main()
{
    for (int i = 0; i < 920; ++i) g_slots[i] = (void*)Never; for (int j = 0; j < 90; ++j) g_thingSlots[j] = (void*)Never;
    g_slots[763] = (void*)SetWanderCentrePoint; g_slots[766] = (void*)SetWanderMinDistance; g_slots[769] = (void*)SetWanderMaxDistance; g_slots[784] = (void*)SetScriptingStateGroup; g_slots[597] = (void*)EntitySetThingAsEnemyOfThing; g_slots[70] = (void*)GetHero;
    g_thingSlots[2] = (void*)ThingGetDefName; g_thingSlots[3] = (void*)ThingGetDataString; g_thingSlots[6] = (void*)ThingGetPos; g_thingSlots[75] = (void*)ThingIsAlive;
    *(void**)&pGlobalScriptDef = g_def; ((CScriptDef*)g_def)->AmbushTradersSentryWanderDistance = 9.5f;
    Reset(); Bandits(3); Run(0, g_expected0);
    Reset(); Bandits(3); g_stopAt = 1; NScript::Access::Run(g_entity); CHECK(g_threads == 0 && g_strings == 0 && g_owners[0] == 5 && g_asked == 1);      // the script is ending: no thread
    *(void**)&pGlobalScriptDef = 0;
    std::printf(g_failed ? "00f08e90_TEST FAIL\n" : "00f08e90_TEST PASS\n");
    return g_failed;
}
