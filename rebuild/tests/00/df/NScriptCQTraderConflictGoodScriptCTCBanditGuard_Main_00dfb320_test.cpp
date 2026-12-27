// Behaviour test for 0x00DFB320 CTC_BanditGuard::Main: runs the row's own function. Every call of the game interface in its order, what is written into the script and the entity, the predicate through the class table in the
// row's object, and every way out: at each question whether the script ends the test says yes once; then nothing more may be called and everything made must be gone.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdarg>
#include <new>
#include "engine/C3DVector.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CIsThingAlive.h"
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#include "engine/CBaseObject.h"
#include "engine/CScriptGameResourceObjectBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
// The script and the entity as far as their names go; the row's object has the function
namespace NScript {
struct Access;
class CQ_TraderConflictGoodScript { public:  class CTC_BanditGuard { private: friend struct NScript::Access; virtual void Main(); }; };
struct Access { static void Run(void* entity) { ((CQ_TraderConflictGoodScript::CTC_BanditGuard*)entity)->CQ_TraderConflictGoodScript::CTC_BanditGuard::Main(); } };
}
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
static void Unexpected(int line) { std::printf("unexpected call, line %d\n", line); std::exit(1); }
#define STUB { Unexpected(__LINE__); }
#define STUBR(x) { Unexpected(__LINE__); return x; }
static char g_log[200][160]; static int g_lines = 0;
static void Log(const char* format, ...) { va_list v; va_start(v, format); if (g_lines == 200) Unexpected(__LINE__); _vsnprintf(g_log[g_lines++], 159, format, v); va_end(v); }
// Strings: a cell whose first word is the text, as in the string data of the game
static int g_strings = 0; struct SCell { const char* Text; long Rest[6]; };
static const void* Str(const char* text) { static SCell cells[64]; static char texts[64][60]; int n = 0; while (cells[n].Text && std::strcmp(cells[n].Text, text)) ++n; if (n == 63) Unexpected(__LINE__); if (!cells[n].Text) { std::strcpy(texts[n], text); cells[n].Text = texts[n]; } return &cells[n]; }
static const char* Text(const CCharString& s) { return (*(const SCell* const*)&s)->Text; }
CCharString::CCharString(const char* text, long) { ++g_strings; *(const void**)this = Str(text); }
CCharString::~CCharString() { --g_strings; }
CCharString FABLE_FASTCALL operator+(const CCharString& left, const CCharString& right) { char s[60]; std::strcpy(s, Text(left)); std::strcat(s, Text(right)); return CCharString(s); }
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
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

CScriptThing::~CScriptThing() { }
// Script objects: class table, the object behind (its own table and its name), and the count of owners
static long g_owners[3]; static void* g_thingSlots[90]; static void* g_implSlots[90]; struct SImpl { void** Table; const char* Name; };
static SImpl* Impl(const char* name) { static SImpl all[16]; static char names[16][40]; int n = 0; while (all[n].Name && std::strcmp(all[n].Name, name)) ++n; if (n == 15) Unexpected(__LINE__); if (!all[n].Name) { all[n].Table = g_implSlots; all[n].Name = std::strcpy(names[n], name); } return &all[n]; }
static void* Make(void** thing, const char* name) { thing[0] = g_thingSlots; thing[1] = Impl(name); thing[2] = g_owners; return thing; }
static const char* Name(const CScriptThing& thing) { const SImpl* i = ((const SImpl* const*)&thing)[1]; return i ? i->Name : "nobody"; }
static const char* At(const C3DVector& at) { return ((const SImpl*)&at)->Name; }                                      // GetPos gives the object itself
static const char* Who(void* self) { return ((SImpl*)self)->Name; }
CScriptThing::CScriptThing(const CScriptThing& other) : PImp(other.PImp) { *(const void**)this = *(const void* const*)&other; }
// Questions: what is in the list is answered yes
static const char* g_fact[12]; static int g_facts; static void Fact(const char* text) { g_fact[g_facts++] = text; }
static bool Is(const char* what, const char* who, const char* by) { char s[100]; std::strcpy(s, what); if (*who) { std::strcat(s, " "); std::strcat(s, who); } if (by) { std::strcat(s, " "); std::strcat(s, by); } bool r = false; for (int i = 0; i < g_facts; ++i) if (!std::strcmp(s, g_fact[i])) r = true; Log("%s = %d", s, r); return r; }
static void __fastcall Never() { Unexpected(__LINE__); }
static void* g_slots[920]; static void* g_game[1] = { g_slots };
static unsigned long g_entity[0x20], g_parent[0x100], g_entityWas[0x20], g_parentWas[0x100]; static void* g_hero[3]; static long g_handle[3];
static int g_threads, g_asked, g_stopAt, g_stopFrame, g_frame, g_startAt, g_numbers, g_objects, g_scene; static float g_dist[3], g_health[2]; static const char* g_exitName;
static void* Hero() { return Make(g_hero, "hero"); }
// The script and the entity: bytes that the function has written, against the last look
static void Look()
{
    for (int i = 0; i < 0x400; ++i) if (((unsigned char*)g_parent)[i] != ((unsigned char*)g_parentWas)[i]) Log("script +%x = %d", i, ((unsigned char*)g_parent)[i]);
    for (int j = 0; j < 0x80; ++j) if (((unsigned char*)g_entity)[j] != ((unsigned char*)g_entityWas)[j]) Log("entity +%x = %d", j, ((unsigned char*)g_entity)[j]);
    std::memcpy(g_parentWas, g_parent, sizeof(g_parent)); std::memcpy(g_entityWas, g_entity, sizeof(g_entity));
}
static void Set(int at, int value) { ((unsigned char*)g_parent)[at] = ((unsigned char*)g_parentWas)[at] = (unsigned char)value; }
static void EachFrame();
static void NextFrame() { Look(); Log("frame %d", ++g_frame); if (g_frame > 40) Unexpected(__LINE__); EachFrame(); }
static bool Ends(void* self) { CHECK(self == g_entity); Look(); ++g_asked; return g_asked == g_stopAt || (g_stopFrame && g_frame >= g_stopFrame); }
bool CEntityScriptBase::IsActiveThreadTerminating() const { return Ends((void*)this); }
// The predicate: asked, copied and destroyed through its class table
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
bool NScript::CIsThingAlive::operator()() const { return Is("Alive", Name(Thing), 0); }
NScript::CPredicateBase* NScript::CIsThingAlive::Clone() const { return new CIsThingAlive(Thing); }
void CEntityScriptBase::SetPredicate(const NScript::CPredicateBase& predicate)
{
    CHECK((void*)this == g_entity); long owners = g_owners[0]; Look(); Log("predicate"); predicate();
    NScript::CPredicateBase* copy = predicate.Clone(); CHECK(g_owners[0] > owners); delete copy; CHECK(g_owners[0] == owners);
}
static void* g_tableAtEnd;
// The handle of the scripted object: made and destroyed once, empty until StartScriptingEntity has filled it
CBaseObject::CBaseObject() { ++g_objects; }
CBaseObject::~CBaseObject() { --g_objects; g_tableAtEnd = *(void**)this; }
void CBaseObject::Validate() const STUB
void CScriptGameResourceObjectScriptedThingBase::SummonerLightningOrbAttackTarget(const CScriptThing& a0) STUB
void CScriptGameResourceObjectScriptedThingBase::FireProjectileWeaponAtTarget(const CScriptThing& a0) STUB
void CScriptGameResourceObjectScriptedThingBase::MoveToPosition(const C3DVector& a0, float a1, EScriptEntityMoveType a2, bool a3, bool a4) STUB
void CScriptGameResourceObjectScriptedThingBase::MoveToThing(const CScriptThing& a0, float a1, EScriptEntityMoveType a2, bool a3, bool a4, bool a5, bool a6) STUB
void CScriptGameResourceObjectScriptedThingBase::FollowPreCalculatedRoute(const CScriptThing& a0, EScriptEntityMoveType a1, bool a2, bool a3) STUB
void CScriptGameResourceObjectScriptedThingBase::FollowThing(const CScriptThing& a0, float a1, bool a2) STUB
void CScriptGameResourceObjectScriptedThingBase::StopFollowingThing(const CScriptThing& a0) STUB
bool CScriptGameResourceObjectScriptedThingBase::IsFollowActionRunning(const CScriptThing& a0) const STUBR(0)
void CScriptGameResourceObjectScriptedThingBase::ClearCommands() STUB
void CScriptGameResourceObjectScriptedThingBase::WaitWhilePerformingTasks() STUB
CScriptThing CScriptGameResourceObjectScriptedThingBase::GetScriptThing() const { Unexpected(__LINE__); return GetScriptThing(); }
void CScriptGameResourceObjectScriptedThingBase::Speak(const CScriptThing& a0, unsigned long a1, ETextGroupSelectionMethod a2, bool a3, bool a4, bool a5) STUB
void CScriptGameResourceObjectScriptedThingBase::Speak(const CScriptThing& a0, const char* a1, ETextGroupSelectionMethod a2, bool a3, bool a4, bool a5) STUB
void CScriptGameResourceObjectScriptedThingBase::AskHeroQuestion(const CScriptThing& a0, const char* a1, const CCharString& a2, const CCharString& a3, const CCharString& a4, bool a5, bool a6) STUB
void CScriptGameResourceObjectScriptedThingBase::Converse(const CScriptGameResourceObjectScriptedThingBase& a0, const char* a1) STUB
void CScriptGameResourceObjectScriptedThingBase::PerformExpression(const CScriptThing& a0, const CCharString& a1) STUB
void CScriptGameResourceObjectScriptedThingBase::PlayAnimation(const CCharString& a0, bool a1, bool a2, bool a3, bool a4, bool a5, bool a6, bool a7) STUB
void CScriptGameResourceObjectScriptedThingBase::PlayCombatAnimation(const CCharString& a0, bool a1, bool a2, bool a3, bool a4, bool a5, bool a6) STUB
void CScriptGameResourceObjectScriptedThingBase::PlayLoopingAnimation(const CCharString& a0, long a1, bool a2, bool a3, bool a4, bool a5, bool a6, bool a7, bool a8) STUB
void CScriptGameResourceObjectScriptedThingBase::ClearAllActions() STUB
void CScriptGameResourceObjectScriptedThingBase::ClearAllActionsIncludingLoopingAnimations() STUB
void CScriptGameResourceObjectScriptedThingBase::MoveToAndPickUpGenericBox(CScriptThing& a0, EScriptEntityMoveType a1, bool a2) STUB
void CScriptGameResourceObjectScriptedThingBase::DropGenericBox() STUB
void CScriptGameResourceObjectScriptedThingBase::UnsheatheWeapons() STUB
bool CScriptGameResourceObjectScriptedThingBase::IsPerformingScriptTask() const STUBR(0)
bool CScriptGameResourceObjectScriptedThingBase::IsFollowingThing() const STUBR(0)
void CScriptGameResourceObjectScriptedThingBase::WaitForEntityToFinishPerformingTasks(const CScriptGameResourceObjectScriptedThingBase& a0) STUB
void CScriptGameResourceObjectScriptedThingBase::Wait(float a0) STUB
void CScriptGameResourceObjectScriptedThingBase::Validate() const STUB
bool CScriptGameResourceObjectScriptedThingBase::IsValid() const { return ((void**)this)[3] != 0; }
void CScriptGameResourceObjectScriptedThingBase::Release() { Log("Release"); CHECK(((void**)this)[3] == g_handle); --*(long*)g_handle; ((void**)this)[2] = ((void**)this)[3] = 0; }
// The game interface: a table of 920 functions, only the ones named here may be called
static void __fastcall NewScriptFrame(void* self, int) { CHECK(self == g_game); NextFrame(); }
static bool __fastcall StartScriptingEntity(void* self, int, const CScriptThing& a0, void** a1, int a2) { CHECK(self == g_game); bool r = g_frame >= g_startAt; Log("StartScriptingEntity %s handle %d = %d", Name(a0), a2, r); if (r) { CHECK(!a1[3]); a1[2] = g_handle; a1[3] = g_handle; ++*(long*)g_handle; } return r; }
static void* __fastcall GetHero(void* self, int) { CHECK(self == g_game); return Hero(); }
static bool __fastcall IsWearingClothingItem(void* self, int, const CScriptThing& a0, const CCharString& a1) { CHECK(self == g_game); char s[120]; std::sprintf(s, "IsWearingClothingItem %s '%s'", Name(a0), Text(a1)); return Is(s, "", 0); }
static long __fastcall AddNewConversation(void* self, int, const CScriptThing& a0, int a1, int a2) { CHECK(self == g_game); Log("AddNewConversation %s %d %d = %d", Name(a0), a1 & 0xff, a2 & 0xff, ++g_numbers); return g_numbers; }
static void __fastcall AddPersonToConversation(void* self, int, int a0, const CScriptThing& a1) { CHECK(self == g_game); Log("AddPersonToConversation %d %s", a0, Name(a1)); }
static void __fastcall AddLineToConversation(void* self, int, int a0, const CCharString& a1, int a2, const CScriptThing& a3, const CScriptThing& a4) { CHECK(self == g_game); Log("AddLineToConversation %d '%s' %d %s %s", a0, Text(a1), a2 & 0xff, Name(a3), Name(a4)); }
// Distances: me to the hero, me to the exit, me to the leader
static float Dist(const CScriptThing& a, const CScriptThing& b) { const char* s = Name(a); if (!std::strcmp(s, "me")) s = Name(b); else CHECK(!std::strcmp(Name(b), "me")); return g_dist[!std::strcmp(s, "hero") ? 0 : !std::strcmp(s, "exit") ? 1 : 2]; }
bool __fastcall IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance) { bool r = Dist(a, b) < distance; Log("Under %s %s %g = %d", Name(a), Name(b), distance, r); return r; }
static void EachFrame()
{
    switch (100 * g_scene + g_frame) {
    case 4: g_dist[0] = 10.0f; break;
    default: break;
    }
}
static const char* const g_expected0[] = {   // whole costume
    "predicate",
    "Alive me = 0",
    "frame 1",
    "StartScriptingEntity me handle 2 = 0",
    "frame 2",
    "StartScriptingEntity me handle 2 = 1",
    "Under me hero 15 = 0",
    "frame 3",
    "Under me hero 15 = 0",
    "frame 4",
    "Under me hero 15 = 1",
    "IsWearingClothingItem hero 'OBJECT_HERO_SHIRT_BANDITCAMP' = 1",
    "IsWearingClothingItem hero 'OBJECT_HERO_TROUSERS_BANDITCAMP' = 1",
    "IsWearingClothingItem hero 'OBJECT_HERO_HAT_BANDITCAMP' = 1",
    "IsWearingClothingItem hero 'OBJECT_HERO_BOOTS_BANDITCAMP' = 1",
    "IsWearingClothingItem hero 'OBJECT_HERO_GLOVES_BANDITCAMP' = 1",
    "AddNewConversation me 0 0 = 1",
    "AddPersonToConversation 1 hero",
    "AddLineToConversation 1 'TEXT_QST_B11_BANDIT_ATTACK_WEARING_BANDIT_COSTUME_10' 0 me hero",
    "Release",
    "script +66 = 1",
    "frame 5",
    "frame 6",
    0
};
static const char* const g_expected1[] = {   // gloves alone
    "predicate",
    "Alive me = 0",
    "frame 1",
    "StartScriptingEntity me handle 2 = 1",
    "Under me hero 15 = 1",
    "IsWearingClothingItem hero 'OBJECT_HERO_SHIRT_BANDITCAMP' = 0",
    "IsWearingClothingItem hero 'OBJECT_HERO_SHIRT_BANDITCAMP' = 0",
    "IsWearingClothingItem hero 'OBJECT_HERO_TROUSERS_BANDITCAMP' = 0",
    "IsWearingClothingItem hero 'OBJECT_HERO_HAT_BANDITCAMP' = 0",
    "IsWearingClothingItem hero 'OBJECT_HERO_BOOTS_BANDITCAMP' = 0",
    "IsWearingClothingItem hero 'OBJECT_HERO_GLOVES_BANDITCAMP' = 1",
    "AddNewConversation me 0 0 = 1",
    "AddPersonToConversation 1 hero",
    "AddLineToConversation 1 'TEXT_QST_B11_BANDIT_ATTACK_WEARING_PART_BANDIT_COSTUME_10' 0 me hero",
    "Release",
    "script +66 = 1",
    "frame 2",
    "frame 3",
    0
};
static const char* const g_expected2[] = {   // shirt alone
    "predicate",
    "Alive me = 0",
    "frame 1",
    "StartScriptingEntity me handle 2 = 1",
    "Under me hero 15 = 1",
    "IsWearingClothingItem hero 'OBJECT_HERO_SHIRT_BANDITCAMP' = 1",
    "IsWearingClothingItem hero 'OBJECT_HERO_TROUSERS_BANDITCAMP' = 0",
    "IsWearingClothingItem hero 'OBJECT_HERO_SHIRT_BANDITCAMP' = 1",
    "AddNewConversation me 0 0 = 1",
    "AddPersonToConversation 1 hero",
    "AddLineToConversation 1 'TEXT_QST_B11_BANDIT_ATTACK_WEARING_PART_BANDIT_COSTUME_10' 0 me hero",
    "Release",
    "script +66 = 1",
    "frame 2",
    0
};
static const char* const g_expected3[] = {   // trousers and hat
    "predicate",
    "Alive me = 0",
    "frame 1",
    "StartScriptingEntity me handle 2 = 1",
    "Under me hero 15 = 1",
    "IsWearingClothingItem hero 'OBJECT_HERO_SHIRT_BANDITCAMP' = 0",
    "IsWearingClothingItem hero 'OBJECT_HERO_SHIRT_BANDITCAMP' = 0",
    "IsWearingClothingItem hero 'OBJECT_HERO_TROUSERS_BANDITCAMP' = 1",
    "AddNewConversation me 0 0 = 1",
    "AddPersonToConversation 1 hero",
    "AddLineToConversation 1 'TEXT_QST_B11_BANDIT_ATTACK_WEARING_PART_BANDIT_COSTUME_10' 0 me hero",
    "Release",
    "script +66 = 1",
    "frame 2",
    0
};
static const char* const g_expected4[] = {   // no costume, first line
    "predicate",
    "Alive me = 0",
    "frame 1",
    "StartScriptingEntity me handle 2 = 1",
    "Under me hero 15 = 1",
    "IsWearingClothingItem hero 'OBJECT_HERO_SHIRT_BANDITCAMP' = 0",
    "IsWearingClothingItem hero 'OBJECT_HERO_SHIRT_BANDITCAMP' = 0",
    "IsWearingClothingItem hero 'OBJECT_HERO_TROUSERS_BANDITCAMP' = 0",
    "IsWearingClothingItem hero 'OBJECT_HERO_HAT_BANDITCAMP' = 0",
    "IsWearingClothingItem hero 'OBJECT_HERO_BOOTS_BANDITCAMP' = 0",
    "IsWearingClothingItem hero 'OBJECT_HERO_GLOVES_BANDITCAMP' = 0",
    "AddNewConversation me 0 0 = 1",
    "AddPersonToConversation 1 hero",
    "AddLineToConversation 1 'TEXT_QST_B11_BANDIT_SECURITY_ATTACK_HERO_10' 0 me hero",
    "Release",
    "script +5c = 1",
    "frame 2",
    0
};
static const char* const g_expected5[] = {   // no costume, second line
    "predicate",
    "Alive me = 0",
    "frame 1",
    "StartScriptingEntity me handle 2 = 1",
    "Under me hero 15 = 1",
    "IsWearingClothingItem hero 'OBJECT_HERO_SHIRT_BANDITCAMP' = 0",
    "IsWearingClothingItem hero 'OBJECT_HERO_SHIRT_BANDITCAMP' = 0",
    "IsWearingClothingItem hero 'OBJECT_HERO_TROUSERS_BANDITCAMP' = 0",
    "IsWearingClothingItem hero 'OBJECT_HERO_HAT_BANDITCAMP' = 0",
    "IsWearingClothingItem hero 'OBJECT_HERO_BOOTS_BANDITCAMP' = 0",
    "IsWearingClothingItem hero 'OBJECT_HERO_GLOVES_BANDITCAMP' = 0",
    "AddNewConversation me 0 0 = 1",
    "AddPersonToConversation 1 hero",
    "AddLineToConversation 1 'TEXT_QST_B11_BANDIT_SECURITY_ATTACK_HERO_20' 0 me hero",
    "Release",
    "script +5c = 0",
    "frame 2",
    0
};
static const char* const g_expected6[] = {   // no costume, a later line
    "predicate",
    "Alive me = 0",
    "frame 1",
    "StartScriptingEntity me handle 2 = 1",
    "Under me hero 15 = 1",
    "IsWearingClothingItem hero 'OBJECT_HERO_SHIRT_BANDITCAMP' = 0",
    "IsWearingClothingItem hero 'OBJECT_HERO_SHIRT_BANDITCAMP' = 0",
    "IsWearingClothingItem hero 'OBJECT_HERO_TROUSERS_BANDITCAMP' = 0",
    "IsWearingClothingItem hero 'OBJECT_HERO_HAT_BANDITCAMP' = 0",
    "IsWearingClothingItem hero 'OBJECT_HERO_BOOTS_BANDITCAMP' = 0",
    "IsWearingClothingItem hero 'OBJECT_HERO_GLOVES_BANDITCAMP' = 0",
    "AddNewConversation me 0 0 = 1",
    "AddPersonToConversation 1 hero",
    "AddLineToConversation 1 'TEXT_QST_B11_BANDIT_SECURITY_ATTACK_HERO_20' 0 me hero",
    "Release",
    "script +5c = 0",
    "frame 2",
    0
};
static const char* const g_expected7[] = {   // costume, but spoken of already
    "predicate",
    "Alive me = 0",
    "frame 1",
    "StartScriptingEntity me handle 2 = 1",
    "Under me hero 15 = 1",
    "AddNewConversation me 0 0 = 1",
    "AddPersonToConversation 1 hero",
    "AddLineToConversation 1 'TEXT_QST_B11_BANDIT_SECURITY_ATTACK_HERO_10' 0 me hero",
    "Release",
    "script +5c = 1",
    "frame 2",
    0
};
static void Reset(int scene)
{
    std::memset(g_entity, 0, sizeof(g_entity)); std::memset(g_parent, 0, sizeof(g_parent)); g_lines = g_strings = g_threads = g_asked = g_stopAt = g_stopFrame = g_frame = g_startAt = g_numbers = g_facts = 0; g_owners[0] = 5; g_handle[0] = 5; g_exitName = "exit"; g_scene = scene;
    g_entity[1] = (unsigned long)g_game; Make((void**)(g_entity + 2), "me"); g_entity[5] = (unsigned long)g_parent;
    switch (scene) {
    case 0: Fact("IsWearingClothingItem hero 'OBJECT_HERO_SHIRT_BANDITCAMP'"); Fact("IsWearingClothingItem hero 'OBJECT_HERO_TROUSERS_BANDITCAMP'"); Fact("IsWearingClothingItem hero 'OBJECT_HERO_HAT_BANDITCAMP'"); Fact("IsWearingClothingItem hero 'OBJECT_HERO_BOOTS_BANDITCAMP'"); Fact("IsWearingClothingItem hero 'OBJECT_HERO_GLOVES_BANDITCAMP'"); g_startAt = 2; g_dist[0] = 20.0f; g_stopFrame = 6; break;
    case 1: Fact("IsWearingClothingItem hero 'OBJECT_HERO_GLOVES_BANDITCAMP'");  g_stopFrame = 3; break;
    case 2: Fact("IsWearingClothingItem hero 'OBJECT_HERO_SHIRT_BANDITCAMP'");  g_stopFrame = 2; break;
    case 3: Fact("IsWearingClothingItem hero 'OBJECT_HERO_TROUSERS_BANDITCAMP'"); Fact("IsWearingClothingItem hero 'OBJECT_HERO_HAT_BANDITCAMP'");  g_stopFrame = 2; break;
    case 4: g_stopFrame = 2; break;
    case 5: Set(0x5c, 1); g_stopFrame = 2; break;
    case 6: Set(0x5c, 5); g_stopFrame = 2; break;
    case 7: Set(0x66, 1); Fact("IsWearingClothingItem hero 'OBJECT_HERO_SHIRT_BANDITCAMP'");  g_stopFrame = 2; break;
    }
    std::memcpy(g_parentWas, g_parent, sizeof(g_parent)); std::memcpy(g_entityWas, g_entity, sizeof(g_entity));
}
static void Gone() { CHECK(g_strings == 2 * g_threads && g_owners[0] == 5 + g_threads && g_handle[0] == 5 && g_objects == 0); }      // what is left belongs to the threads
static void Run(int scene, const char* const* expected)
{
    static char all[200][160]; int lines = 0; while (expected[lines]) ++lines;
    Reset(scene); NScript::Access::Run(g_entity); Look(); Gone(); int questions = g_asked;
    CHECK(g_lines == lines); bool same = g_lines == lines; for (int n = 0; n < g_lines && n < lines; ++n) if (std::strcmp(g_log[n], expected[n])) { ++g_failed; same = false; }
    if (!same) { for (int m = 0; m < g_lines; ++m) std::printf("LOG x|%s\n", g_log[m]); std::printf("LOG x|=\n"); }
    int whole = g_lines; std::memcpy(all, g_log, sizeof(all));
    for (int k = 1; k <= questions; ++k) {                                                                      // every way out
        Reset(scene); g_stopAt = k; NScript::Access::Run(g_entity); Look(); CHECK(g_asked == k && g_lines <= whole); Gone();
        for (int j = 0; j < g_lines; ++j) CHECK(!std::strcmp(all[j], g_log[j]));
    }
}
// The deleting destructor of the handle, slot 0 of its class table in the row's object; constructor and destructor are declared only here, so the object must have them
static unsigned long g_place[6]; static int g_deletedPlace, g_deletedInfo, g_deleteFunc; static CCPPointerInfo* g_info; static int g_data;
void __cdecl operator delete(void* block) { if (block == g_place + 1) { CHECK(g_objects == 0); ++g_deletedPlace; } else if (block && block == g_info) { CHECK(g_deleteFunc == 1); ++g_deletedInfo; } else std::free(block); }
static void __fastcall DeleteData(void* data) { CHECK(data == &g_data && g_objects == 1); ++g_deleteFunc; }
static void DeletingDestructor()
{
    typedef void* (__fastcall* TSlot0)(void* self, int, unsigned int flags); static unsigned long info[3]; g_objects = 0;
    for (int owners = 0; owners < 3; ++owners) for (unsigned int flags = 0; flags < 4; ++flags) {                // no counted block, the last owner, one of two
        std::memset(g_place, 0xcc, sizeof(g_place)); g_deletedPlace = g_deletedInfo = g_deleteFunc = 0;
        CScriptGameResourceObjectScriptedThingBase* handle = new (g_place + 1) CScriptGameResourceObjectScriptedThingBase; CHECK(g_objects == 1 && g_place[3] == 0 && g_place[4] == 0);
        g_info = owners ? new (info) CCPPointerInfo(owners, DeleteData, &g_data) : 0; g_place[3] = owners ? (unsigned long)&g_data : 0; g_place[4] = (unsigned long)g_info;
        void* table = *(void**)handle; g_tableAtEnd = 0; void* result = (*(TSlot0**)handle)[0](handle, 0, flags);
        CHECK(result == handle && g_objects == 0 && g_deletedPlace == (int)(flags & 1));
        CHECK(g_deleteFunc == (owners == 1) && g_deletedInfo == (owners == 1) && (owners != 2 || info[0] == 1));
        CHECK(g_tableAtEnd && g_tableAtEnd != table && *(void**)g_tableAtEnd != *(void**)table);                  // the base part has its own table by then
        CHECK(g_place[0] == 0xcccccccc && g_place[5] == 0xcccccccc);
    }
}
int main()
{
    for (int i = 0; i < 920; ++i) g_slots[i] = (void*)Never; for (int j = 0; j < 90; ++j) g_thingSlots[j] = g_implSlots[j] = (void*)Never;
    g_slots[7] = (void*)NewScriptFrame; g_slots[8] = (void*)StartScriptingEntity; g_slots[70] = (void*)GetHero; g_slots[187] = (void*)IsWearingClothingItem; g_slots[364] = (void*)AddNewConversation; g_slots[365] = (void*)AddPersonToConversation; g_slots[366] = (void*)AddLineToConversation;
    Run(0, g_expected0);
    Run(1, g_expected1);
    Run(2, g_expected2);
    Run(3, g_expected3);
    Run(4, g_expected4);
    Run(5, g_expected5);
    Run(6, g_expected6);
    Run(7, g_expected7);
    DeletingDestructor();
    std::printf(g_failed ? "00dfb320_TEST FAIL\n" : "00dfb320_TEST PASS\n");
    return g_failed != 0;
}
