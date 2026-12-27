// Behaviour test for 0x00D1E3E0 CGuardHoldingBandit::Main: runs the row's own function. Every call of the game interface in its order, what is written into the script and the entity, the predicate through the class table in the
// row's object, and every way out: at each question whether the script ends the test says yes once; then nothing more may be called and everything made must be gone.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdarg>
#include <new>
#include "engine/C3DVector.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/EHeroAbility.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CIsThingConscious.h"
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR
#include "engine/CBaseObject.h"
#include "engine/CScriptGameResourceObjectBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
// The script and the entity as far as their names go; the row's object has the function
namespace NScript {
struct Access;
class CQ_BreakSiegeScript { public:  class CGuardHoldingBandit { private: friend struct NScript::Access; virtual void Main(); }; };
struct Access { static void Run(void* entity) { ((CQ_BreakSiegeScript::CGuardHoldingBandit*)entity)->CQ_BreakSiegeScript::CGuardHoldingBandit::Main(); } };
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
CCharString::CCharString() { ++g_strings; *(void**)this = 0; }
CCharString FABLE_FASTCALL operator+(const char* left, const CCharString& right) { char s[60]; std::strcpy(s, left); std::strcat(s, Text(right)); return CCharString(s); }
CCharString FABLE_FASTCALL operator+(const CCharString& left, const char* right) { char s[60]; std::strcpy(s, Text(left)); std::strcat(s, right); return CCharString(s); }
template <> long FABLE_FASTCALL CBasicString<char>::Compare(const char* left, const char* right) { return std::strcmp(left, right); }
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
static int g_threads, g_asked, g_stopAt, g_stopFrame, g_frame, g_startAt, g_numbers, g_objects, g_scene; static float g_dist[3], g_health[2]; static const char* g_expression; static const char* g_exitName;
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
inline NScript::CIsThingConscious::CIsThingConscious(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingConscious::~CIsThingConscious() { }
bool NScript::CIsThingConscious::operator()() const { return Is("Conscious", Name(Thing), 0); }
NScript::CPredicateBase* NScript::CIsThingConscious::Clone() const { return new CIsThingConscious(Thing); }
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
static bool __fastcall OfMsgExpressionPerformedTo(void** self, int, CCharString& expression) { CHECK(!std::strcmp(Who(self[1]), "me")); if (!g_expression) return false; if (*g_expression == '-') { *(const void**)&expression = 0; Log("expression without a text"); return true; } *(const void**)&expression = Str(g_expression); Log("expression '%s'", g_expression); return true; }
static void* __fastcall OfGetDataString(void** self, int, void* out) { CHECK(!std::strcmp(Who(self[1]), "me")); return new (out) CCharString("DATA"); }
// The game interface: a table of 920 functions, only the ones named here may be called
static void __fastcall NewScriptFrame(void* self, int) { CHECK(self == g_game); NextFrame(); }
static bool __fastcall StartScriptingEntity(void* self, int, const CScriptThing& a0, void** a1, int a2) { CHECK(self == g_game); bool r = g_frame >= g_startAt; Log("StartScriptingEntity %s handle %d = %d", Name(a0), a2, r); if (r) { CHECK(!a1[3]); a1[2] = g_handle; a1[3] = g_handle; ++*(long*)g_handle; } return r; }
static void __fastcall ModifyThingHealth(void* self, int, const CScriptThing& a0, float a1, int a2) { CHECK(self == g_game); Log("ModifyThingHealth %s %g %d", Name(a0), a1, a2 & 0xff); }
static float __fastcall GetHealth(void* self, int, const CScriptThing& a0) { CHECK(self == g_game); float r = g_health[std::strcmp(Name(a0), "one") != 0]; Log("GetHealth %s = %g", Name(a0), r); return r; }
static void __fastcall EntitySetAsKillable(void* self, int, const CScriptThing& a0, int a1, int a2) { CHECK(self == g_game); Log("EntitySetAsKillable %s %d %d", Name(a0), a1 & 0xff, a2 & 0xff); }
static void __fastcall EntitySetAsToAddToComboMultiplierWhenHit(void* self, int, const CScriptThing& a0, int a1) { CHECK(self == g_game); Log("EntitySetAsToAddToComboMultiplierWhenHit %s %d", Name(a0), a1 & 0xff); }
static void* __fastcall GetThingWithScriptName(void* self, int, void* out, const CCharString& a0) { CHECK(self == g_game); Log("GetThingWithScriptName '%s'", Text(a0)); ++g_owners[0]; return Make((void**)out, Text(a0)); }
static void __fastcall EntitySetThingAsAllyOfThing(void* self, int, const CScriptThing& a0, const CScriptThing& a1) { CHECK(self == g_game); Log("EntitySetThingAsAllyOfThing %s %s", Name(a0), Name(a1)); }
static void __fastcall EntitySetFacingAngleTowardsThing(void* self, int, const CScriptThing& a0, const CScriptThing& a1, int a2) { CHECK(self == g_game); Log("EntitySetFacingAngleTowardsThing %s %s %d", Name(a0), Name(a1), a2 & 0xff); }
static void* __fastcall GetHero(void* self, int) { CHECK(self == g_game); return Hero(); }
static long __fastcall AddNewConversation(void* self, int, const CScriptThing& a0, int a1, int a2) { CHECK(self == g_game); Log("AddNewConversation %s %d %d = %d", Name(a0), a1 & 0xff, a2 & 0xff, ++g_numbers); return g_numbers; }
static void __fastcall AddPersonToConversation(void* self, int, int a0, const CScriptThing& a1) { CHECK(self == g_game); Log("AddPersonToConversation %d %s", a0, Name(a1)); }
static void __fastcall AddLineToConversation(void* self, int, int a0, const CCharString& a1, int a2, const CScriptThing& a3, const CScriptThing& a4) { CHECK(self == g_game); Log("AddLineToConversation %d '%s' %d %s %s", a0, Text(a1), a2 & 0xff, Name(a3), Name(a4)); }
static void __fastcall RemoveThing(void* self, int, const CScriptThing& a0, int a1, int a2) { CHECK(self == g_game); Log("RemoveThing %s %d %d", Name(a0), a1 & 0xff, a2 & 0xff); }
static bool __fastcall ThingMsgIsTalkedToBy(void* self, int, const CCharString& name) { return Is("MsgIsTalkedToBy", Who(self), Text(name)); }
static bool __fastcall OfMsgIsTalkedToBy(void** self, int, const CCharString& name) { return ThingMsgIsTalkedToBy(self[1], 0, name); }
static bool __fastcall ThingMsgIsHitBy(void* self, int, const CCharString& name) { return Is("MsgIsHitBy", Who(self), Text(name)); }
static bool __fastcall OfMsgIsHitBy(void** self, int, const CCharString& name) { return ThingMsgIsHitBy(self[1], 0, name); }
static bool __fastcall ThingMsgIsHitByAnySpecialAbilityFrom(void* self, int, const CCharString& name) { return Is("MsgIsHitByAnySpecialAbilityFrom", Who(self), Text(name)); }
static bool __fastcall OfMsgIsHitByAnySpecialAbilityFrom(void** self, int, const CCharString& name) { return ThingMsgIsHitByAnySpecialAbilityFrom(self[1], 0, name); }
static bool __fastcall OfMsgIsHitBySpecialAbilityFrom(void** self, int, int ability, const CCharString& name) { CHECK(ability == HERO_ABILITY_HEAL_LIFE_SPELL); return Is("MsgIsHitBySpecialAbilityFrom", Who(self[1]), Text(name)); }
static void __fastcall OfSetFriendsWithEverythingFlag(void** self, int, int on) { Log("SetFriendsWithEverythingFlag %s %d", Who(self[1]), on & 0xff); }
static void EachFrame()
{
    switch (100 * g_scene + g_frame) {
    case 5: Set(0x4c, 1); break;
    case 7: Set(0x54, 1); break;
    case 102: Fact("MsgIsTalkedToBy me SCRIPT_NAME_HERO"); break;
    case 103: g_facts = 1; Fact("MsgIsHitBy me SCRIPT_NAME_HERO"); break;
    case 104: g_facts = 1; Fact("MsgIsHitByAnySpecialAbilityFrom me SCRIPT_NAME_HERO"); break;
    case 105: Fact("MsgIsHitBySpecialAbilityFrom me SCRIPT_NAME_HERO"); break;
    case 106: g_facts = 1; Set(0x54, 1); break;
    case 202: g_expression = "EXPRESSION_FOLLOW"; break;
    case 203: g_expression = "EXPRESSION_WAIT"; break;
    case 204: g_expression = ""; break;
    case 205: g_expression = "EXPRESSION_FOLLO"; break;
    case 206: g_expression = "-"; break;
    case 207: g_expression = 0; Set(0x54, 1); break;
    default: break;
    }
}
static const char* const g_expected0[] = {   // nothing happens, the leader is freed
    "predicate",
    "Conscious me = 0",
    "frame 1",
    "StartScriptingEntity me handle 4 = 0",
    "frame 2",
    "StartScriptingEntity me handle 4 = 1",
    "GetHealth me = 0.25",
    "ModifyThingHealth me 0.75 0",
    "EntitySetAsKillable me 0 0",
    "EntitySetAsToAddToComboMultiplierWhenHit me 0",
    "GetThingWithScriptName 'ImprisonedBanditLeader'",
    "EntitySetThingAsAllyOfThing me ImprisonedBanditLeader",
    "EntitySetThingAsAllyOfThing ImprisonedBanditLeader me",
    "frame 3",
    "MsgIsTalkedToBy me SCRIPT_NAME_HERO = 0",
    "MsgIsHitBy me SCRIPT_NAME_HERO = 0",
    "MsgIsHitByAnySpecialAbilityFrom me SCRIPT_NAME_HERO = 0",
    "frame 4",
    "MsgIsTalkedToBy me SCRIPT_NAME_HERO = 0",
    "MsgIsHitBy me SCRIPT_NAME_HERO = 0",
    "MsgIsHitByAnySpecialAbilityFrom me SCRIPT_NAME_HERO = 0",
    "frame 5",
    "MsgIsTalkedToBy me SCRIPT_NAME_HERO = 0",
    "MsgIsHitBy me SCRIPT_NAME_HERO = 0",
    "MsgIsHitByAnySpecialAbilityFrom me SCRIPT_NAME_HERO = 0",
    "EntitySetAsKillable me 0 1",
    "Release",
    "frame 6",
    "frame 7",
    "RemoveThing me 0 1",
    0
};
static const char* const g_expected1[] = {   // spoken to, hit, hit by a spell, healed
    "predicate",
    "Conscious me = 0",
    "frame 1",
    "StartScriptingEntity me handle 4 = 1",
    "GetHealth me = 1",
    "ModifyThingHealth me 0 0",
    "EntitySetAsKillable me 0 0",
    "EntitySetAsToAddToComboMultiplierWhenHit me 0",
    "GetThingWithScriptName 'ImprisonedBanditLeader'",
    "EntitySetThingAsAllyOfThing me ImprisonedBanditLeader",
    "EntitySetThingAsAllyOfThing ImprisonedBanditLeader me",
    "frame 2",
    "MsgIsTalkedToBy me SCRIPT_NAME_HERO = 1",
    "EntitySetFacingAngleTowardsThing me hero 0",
    "AddNewConversation me 0 0 = 1",
    "AddPersonToConversation 1 hero",
    "AddLineToConversation 1 'TEXT_QST_018_DATA_STAY_BACK' 0 me hero",
    "MsgIsHitBy me SCRIPT_NAME_HERO = 0",
    "MsgIsHitByAnySpecialAbilityFrom me SCRIPT_NAME_HERO = 0",
    "frame 3",
    "MsgIsTalkedToBy me SCRIPT_NAME_HERO = 1",
    "EntitySetFacingAngleTowardsThing me hero 0",
    "AddNewConversation me 0 0 = 2",
    "AddPersonToConversation 2 hero",
    "AddLineToConversation 2 'TEXT_QST_018_DATA_STAY_BACK' 0 me hero",
    "MsgIsHitBy me SCRIPT_NAME_HERO = 1",
    "EntitySetFacingAngleTowardsThing me hero 0",
    "AddNewConversation me 0 0 = 3",
    "AddPersonToConversation 3 hero",
    "AddLineToConversation 3 'TEXT_QST_018_DATA_ON_HIT' 0 me hero",
    "EntitySetThingAsAllyOfThing hero me",
    "EntitySetThingAsAllyOfThing me hero",
    "frame 4",
    "MsgIsTalkedToBy me SCRIPT_NAME_HERO = 1",
    "EntitySetFacingAngleTowardsThing me hero 0",
    "AddNewConversation me 0 0 = 4",
    "AddPersonToConversation 4 hero",
    "AddLineToConversation 4 'TEXT_QST_018_DATA_STAY_BACK' 0 me hero",
    "MsgIsHitBy me SCRIPT_NAME_HERO = 0",
    "MsgIsHitByAnySpecialAbilityFrom me SCRIPT_NAME_HERO = 1",
    "MsgIsHitBySpecialAbilityFrom me SCRIPT_NAME_HERO = 0",
    "EntitySetFacingAngleTowardsThing me hero 0",
    "AddNewConversation me 0 0 = 5",
    "AddPersonToConversation 5 hero",
    "AddLineToConversation 5 'TEXT_QST_018_DATA_ON_HIT' 0 me hero",
    "EntitySetThingAsAllyOfThing hero me",
    "EntitySetThingAsAllyOfThing me hero",
    "frame 5",
    "MsgIsTalkedToBy me SCRIPT_NAME_HERO = 1",
    "EntitySetFacingAngleTowardsThing me hero 0",
    "AddNewConversation me 0 0 = 6",
    "AddPersonToConversation 6 hero",
    "AddLineToConversation 6 'TEXT_QST_018_DATA_STAY_BACK' 0 me hero",
    "MsgIsHitBy me SCRIPT_NAME_HERO = 0",
    "MsgIsHitByAnySpecialAbilityFrom me SCRIPT_NAME_HERO = 1",
    "MsgIsHitBySpecialAbilityFrom me SCRIPT_NAME_HERO = 1",
    "frame 6",
    "MsgIsTalkedToBy me SCRIPT_NAME_HERO = 1",
    "EntitySetFacingAngleTowardsThing me hero 0",
    "AddNewConversation me 0 0 = 7",
    "AddPersonToConversation 7 hero",
    "AddLineToConversation 7 'TEXT_QST_018_DATA_STAY_BACK' 0 me hero",
    "MsgIsHitBy me SCRIPT_NAME_HERO = 0",
    "MsgIsHitByAnySpecialAbilityFrom me SCRIPT_NAME_HERO = 0",
    "EntitySetAsKillable me 0 1",
    "Release",
    "RemoveThing me 0 1",
    0
};
static const char* const g_expected2[] = {   // expressions
    "predicate",
    "Conscious me = 0",
    "frame 1",
    "StartScriptingEntity me handle 4 = 1",
    "GetHealth me = 1",
    "ModifyThingHealth me 0 0",
    "EntitySetAsKillable me 0 0",
    "EntitySetAsToAddToComboMultiplierWhenHit me 0",
    "GetThingWithScriptName 'ImprisonedBanditLeader'",
    "EntitySetThingAsAllyOfThing me ImprisonedBanditLeader",
    "EntitySetThingAsAllyOfThing ImprisonedBanditLeader me",
    "frame 2",
    "MsgIsTalkedToBy me SCRIPT_NAME_HERO = 0",
    "MsgIsHitBy me SCRIPT_NAME_HERO = 0",
    "MsgIsHitByAnySpecialAbilityFrom me SCRIPT_NAME_HERO = 0",
    "expression 'EXPRESSION_FOLLOW'",
    "EntitySetFacingAngleTowardsThing me hero 0",
    "AddNewConversation me 0 0 = 1",
    "AddPersonToConversation 1 hero",
    "AddLineToConversation 1 'TEXT_QST_018_DATA_WONT_FOLLOW' 0 me hero",
    "frame 3",
    "MsgIsTalkedToBy me SCRIPT_NAME_HERO = 0",
    "MsgIsHitBy me SCRIPT_NAME_HERO = 0",
    "MsgIsHitByAnySpecialAbilityFrom me SCRIPT_NAME_HERO = 0",
    "expression 'EXPRESSION_WAIT'",
    "frame 4",
    "MsgIsTalkedToBy me SCRIPT_NAME_HERO = 0",
    "MsgIsHitBy me SCRIPT_NAME_HERO = 0",
    "MsgIsHitByAnySpecialAbilityFrom me SCRIPT_NAME_HERO = 0",
    "expression ''",
    "frame 5",
    "MsgIsTalkedToBy me SCRIPT_NAME_HERO = 0",
    "MsgIsHitBy me SCRIPT_NAME_HERO = 0",
    "MsgIsHitByAnySpecialAbilityFrom me SCRIPT_NAME_HERO = 0",
    "expression 'EXPRESSION_FOLLO'",
    "frame 6",
    "MsgIsTalkedToBy me SCRIPT_NAME_HERO = 0",
    "MsgIsHitBy me SCRIPT_NAME_HERO = 0",
    "MsgIsHitByAnySpecialAbilityFrom me SCRIPT_NAME_HERO = 0",
    "expression without a text",
    "frame 7",
    "MsgIsTalkedToBy me SCRIPT_NAME_HERO = 0",
    "MsgIsHitBy me SCRIPT_NAME_HERO = 0",
    "MsgIsHitByAnySpecialAbilityFrom me SCRIPT_NAME_HERO = 0",
    "EntitySetAsKillable me 0 1",
    "Release",
    "RemoveThing me 0 1",
    0
};
static void Reset(int scene)
{
    std::memset(g_entity, 0, sizeof(g_entity)); std::memset(g_parent, 0, sizeof(g_parent)); g_lines = g_strings = g_threads = g_asked = g_stopAt = g_stopFrame = g_frame = g_startAt = g_numbers = g_facts = 0; g_expression = 0; g_health[0] = g_health[1] = 1.0f; g_owners[0] = 5; g_handle[0] = 5; g_exitName = "exit"; g_scene = scene;
    g_entity[1] = (unsigned long)g_game; Make((void**)(g_entity + 2), "me"); g_entity[5] = (unsigned long)g_parent;
    switch (scene) {
    case 0: g_startAt = 2; g_health[1] = 0.25f; break;
    case 1:  break;
    case 2:  break;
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
    g_slots[7] = (void*)NewScriptFrame; g_slots[8] = (void*)StartScriptingEntity; g_slots[265] = (void*)ModifyThingHealth; g_slots[264] = (void*)GetHealth; g_slots[517] = (void*)EntitySetAsKillable; g_slots[526] = (void*)EntitySetAsToAddToComboMultiplierWhenHit; g_slots[72] = (void*)GetThingWithScriptName; g_slots[599] = (void*)EntitySetThingAsAllyOfThing; g_slots[475] = (void*)EntitySetFacingAngleTowardsThing; g_slots[70] = (void*)GetHero; g_slots[364] = (void*)AddNewConversation; g_slots[365] = (void*)AddPersonToConversation; g_slots[366] = (void*)AddLineToConversation; g_slots[108] = (void*)RemoveThing;
    g_implSlots[27] = (void*)ThingMsgIsTalkedToBy; g_thingSlots[27] = (void*)OfMsgIsTalkedToBy; g_implSlots[21] = (void*)ThingMsgIsHitBy; g_thingSlots[21] = (void*)OfMsgIsHitBy; g_implSlots[42] = (void*)ThingMsgIsHitByAnySpecialAbilityFrom; g_thingSlots[42] = (void*)OfMsgIsHitByAnySpecialAbilityFrom; g_thingSlots[41] = (void*)OfMsgIsHitBySpecialAbilityFrom; g_thingSlots[67] = (void*)OfSetFriendsWithEverythingFlag;
    g_thingSlots[29] = (void*)OfMsgExpressionPerformedTo; g_thingSlots[3] = (void*)OfGetDataString;
    Run(0, g_expected0);
    Run(1, g_expected1);
    Run(2, g_expected2);
    DeletingDestructor();
    std::printf(g_failed ? "00d1e3e0_TEST FAIL\n" : "00d1e3e0_TEST PASS\n");
    return g_failed != 0;
}
