// Behaviour test for 0x00D71B30 CHTG_Prisoner::Main: runs the row's own function. Every call of the game interface in its order, what is written into the script and the entity, the predicate through the class table in the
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
#define FABLE_RETAIL_CSCRIPTTHING_PROTECTED_NULLSTRING_PASS32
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
#include "engine/CBaseObject.h"
#include "engine/CScriptGameResourceObjectBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
// The script and the entity as far as their names go; the row's object has the function
namespace NScript {
struct Access;
class CQ_HangingTreeGoodScript { public:  class CHTG_Prisoner { private: friend struct NScript::Access; virtual void Main(); }; };
struct Access { static void Run(void* entity) { ((CQ_HangingTreeGoodScript::CHTG_Prisoner*)entity)->CQ_HangingTreeGoodScript::CHTG_Prisoner::Main(); } };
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
bool CCharString::operator!=(const char* text) const { return std::strcmp(Text(*this), text) != 0; }
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
CCharString CScriptThing::GetDefName() const { Unexpected(__LINE__); return GetDefName(); }
CCharString CScriptThing::GetDataString() const { Unexpected(__LINE__); return GetDataString(); }
void CScriptThing::SetDataString(const CCharString& a0) STUB
C3DVector CScriptThing::GetFocalPos() const { Unexpected(__LINE__); return GetFocalPos(); }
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
bool CScriptThing::IsDead() const STUBR(0)
bool CScriptThing::IsNull() const STUBR(0)
bool CScriptThing::IsEqualTo(const CScriptThing& a0) const STUBR(0)

CScriptThing::~CScriptThing() { }
CScriptThing& CScriptThing::operator=(const CScriptThing& other) { PImp = other.PImp; return *this; }
C3DVector CScriptThing::NullCoord;
CCharString CScriptThing::NullString("");
// Script objects: class table, the object behind (its own table and its name), and the count of owners
static long g_owners[3]; static void* g_thingSlots[90]; static void* g_implSlots[90]; struct SImpl { void** Table; const char* Name; };
static SImpl* Impl(const char* name) { static SImpl all[16]; static char names[16][40]; int n = 0; while (all[n].Name && std::strcmp(all[n].Name, name)) ++n; if (n == 15) Unexpected(__LINE__); if (!all[n].Name) { all[n].Table = g_implSlots; all[n].Name = std::strcpy(names[n], name); } return &all[n]; }
static void* Make(void** thing, const char* name) { thing[0] = g_thingSlots; thing[1] = Impl(name); thing[2] = g_owners; return thing; }
static const char* Name(const CScriptThing& thing) { const SImpl* i = ((const SImpl* const*)&thing)[1]; return i ? i->Name : "nobody"; }
static const char* At(const C3DVector& at) { return ((const SImpl*)&at)->Name; }                                      // GetPos gives the object itself
static const char* Who(void* self) { return ((SImpl*)self)->Name; }
CScriptThing::CScriptThing(const CScriptThing& other) : PImp(other.PImp) { *(const void**)this = *(const void* const*)&other; }
// Questions: what is in the list is answered yes
static const char* g_fact[8]; static int g_facts; static void Fact(const char* text) { g_fact[g_facts++] = text; }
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
// The handle of the scripted object: made and destroyed once, empty until StartScriptingEntity has filled it
CBaseObject::CBaseObject() { ++g_objects; }
CBaseObject::~CBaseObject() { --g_objects; }
void CBaseObject::Validate() const STUB
void CScriptGameResourceObjectScriptedThingBase::SummonerLightningOrbAttackTarget(const CScriptThing& a0) STUB
void CScriptGameResourceObjectScriptedThingBase::FireProjectileWeaponAtTarget(const CScriptThing& a0) STUB
void CScriptGameResourceObjectScriptedThingBase::MoveToPosition(const C3DVector& a0, float a1, EScriptEntityMoveType a2, bool a3, bool a4) { CHECK(g_objects == 1); Log("MoveToPosition %s %g %d %d %d", At(a0), a1, (int)a2, a3, a4); }
void CScriptGameResourceObjectScriptedThingBase::MoveToThing(const CScriptThing& a0, float a1, EScriptEntityMoveType a2, bool a3, bool a4, bool a5, bool a6) STUB
void CScriptGameResourceObjectScriptedThingBase::FollowPreCalculatedRoute(const CScriptThing& a0, EScriptEntityMoveType a1, bool a2, bool a3) STUB
void CScriptGameResourceObjectScriptedThingBase::FollowThing(const CScriptThing& a0, float a1, bool a2) { CHECK(g_objects == 1); Log("FollowThing %s %g %d", Name(a0), a1, a2); }
void CScriptGameResourceObjectScriptedThingBase::StopFollowingThing(const CScriptThing& a0) STUB
bool CScriptGameResourceObjectScriptedThingBase::IsFollowActionRunning(const CScriptThing& a0) const STUBR(0)
void CScriptGameResourceObjectScriptedThingBase::ClearCommands() { CHECK(g_objects == 1); Log("ClearCommands"); }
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
bool CScriptGameResourceObjectScriptedThingBase::IsPerformingScriptTask() const { CHECK(g_objects == 1); return Is("IsPerformingScriptTask", "", 0); }
bool CScriptGameResourceObjectScriptedThingBase::IsFollowingThing() const STUBR(0)
void CScriptGameResourceObjectScriptedThingBase::WaitForEntityToFinishPerformingTasks(const CScriptGameResourceObjectScriptedThingBase& a0) STUB
void CScriptGameResourceObjectScriptedThingBase::Wait(float a0) STUB
void CScriptGameResourceObjectScriptedThingBase::Validate() const STUB
bool CScriptGameResourceObjectScriptedThingBase::IsValid() const { bool r = ((void* const*)this)[2] != 0; Log("IsValid = %d", r); return r; }
void CScriptGameResourceObjectScriptedThingBase::Release() { Log("Release"); CHECK(((void**)this)[3] == g_handle); --g_handle[0]; ((void**)this)[2] = ((void**)this)[3] = 0; }
// The game interface: a table of 920 functions, only the ones named here may be called
static void __fastcall NewScriptFrame(void* self, int) { CHECK(self == g_game); NextFrame(); }
static bool __fastcall StartScriptingEntity(void* self, int, const CScriptThing& a0, void** a1, int a2) { CHECK(self == g_game); bool r = g_frame >= g_startAt; Log("StartScriptingEntity %s handle %d = %d", Name(a0), a2, r); if (r) { CHECK(!a1[3]); a1[2] = g_handle; a1[3] = g_handle; ++*(long*)g_handle; } return r; }
static void __fastcall EntitySetAsHavingBoundHands(void* self, int, CScriptThing& a0, int a1) { CHECK(self == g_game); Log("EntitySetAsHavingBoundHands %s %d", Name(a0), a1 & 0xff); }
static void __fastcall SetIsThingForcePushable(void* self, int, const CScriptThing& a0, int a1) { CHECK(self == g_game); Log("SetIsThingForcePushable %s %d", Name(a0), a1 & 0xff); }
static void* __fastcall GetNearestWithDefName(void* self, int, void* out, const CScriptThing& a0, const CCharString& a1) { CHECK(self == g_game); Log("GetNearestWithDefName %s '%s'", Name(a0), Text(a1)); ++g_owners[0]; return Make((void**)out, "exit"); }
static long __fastcall AddNewConversation(void* self, int, const CScriptThing& a0, int a1, int a2) { CHECK(self == g_game); Log("AddNewConversation %s %d %d = %d", Name(a0), a1 & 0xff, a2 & 0xff, ++g_numbers); return g_numbers; }
static void __fastcall AddPersonToConversation(void* self, int, int a0, const CScriptThing& a1) { CHECK(self == g_game); Log("AddPersonToConversation %d %s", a0, Name(a1)); }
static void* __fastcall GetHero(void* self, int) { CHECK(self == g_game); return Hero(); }
static void __fastcall AddLineToConversation(void* self, int, int a0, const CCharString& a1, int a2, const CScriptThing& a3, const CScriptThing& a4) { CHECK(self == g_game); Log("AddLineToConversation %d '%s' %d %s %s", a0, Text(a1), a2 & 0xff, Name(a3), Name(a4)); }
static void __fastcall Pause(void* self, int, float a0) { CHECK(self == g_game); Log("Pause %g", a0); }
static bool __fastcall ThingIsAlive(void* self, int) { return Is("IsAlive", Who(self), 0); }
static bool __fastcall OfIsAlive(void** self, int) { return ThingIsAlive(self[1], 0); }
static const CCharString& __fastcall ThingGetName(void* self, int) { CHECK(!std::strcmp(Who(self), "exit")); static const void* cell[1]; cell[0] = Str(g_exitName); return *(const CCharString*)cell; }
static void* __fastcall ThingGetPos(void* self, int) { return self; }
// Distances: me to the hero, me to the exit, me to the leader
static float Dist(const CScriptThing& a, const CScriptThing& b) { const char* s = Name(a); if (!std::strcmp(s, "me")) s = Name(b); else CHECK(!std::strcmp(Name(b), "me")); return g_dist[!std::strcmp(s, "hero") ? 0 : !std::strcmp(s, "exit") ? 1 : 2]; }
bool __fastcall IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance) { bool r = Dist(a, b) < distance; Log("Under %s %s %g = %d", Name(a), Name(b), distance, r); return r; }
bool __fastcall IsDistanceBetweenThingsOver(const CScriptThing& a, const CScriptThing& b, float distance) { bool r = Dist(a, b) > distance; Log("Over %s %s %g = %d", Name(a), Name(b), distance, r); return r; }
void __fastcall FadeOutAndKillEntity(const CScriptThing& thing, float time, bool fade, bool kill) { Log("FadeOutAndKillEntity %s %g %d %d", Name(thing), time, fade, kill); }
const CCharString& CCharString::operator=(const char* text) { Log("script +%x is '%s'", (int)((char*)this - (char*)g_parent), text); return *this; }
static void EachFrame()
{
    switch (100 * g_scene + g_frame) {
    case 4: Set(0x49, 1); break;
    case 6: Set(0x5c, 2); break;
    case 8: Set(0x5c, 3); break;
    case 10: Set(0x5c, 7); break;
    case 11: Set(0x5c, 2); break;
    case 12: Set(0x5c, 7); break;
    case 104: g_dist[2] = 5.0f; Fact("IsPerformingScriptTask"); break;
    case 106: g_dist[0] = 2.0f; break;
    case 108: g_dist[0] = 6.0f; break;
    case 110: g_facts = 0; break;
    case 111: Set(0x5c, 7); break;
    case 204: Set(0x5c, 7); break;
    case 303: Set(0x5c, 7); break;
    default: break;
    }
}
static const char* const g_expected0[] = {   // waits for the script and the party, follows, is let go
    "predicate",
    "Alive me = 0",
    "frame 1",
    "IsValid = 0",
    "StartScriptingEntity me handle 4 = 0",
    "frame 2",
    "StartScriptingEntity me handle 4 = 1",
    "EntitySetAsHavingBoundHands me 1",
    "SetIsThingForcePushable me 0",
    "frame 3",
    "frame 4",
    "frame 5",
    "ClearCommands",
    "frame 6",
    "frame 7",
    "FollowThing leader 1 1",
    "frame 8",
    "frame 9",
    "ClearCommands",
    "frame 10",
    "ClearCommands",
    "IsValid = 1",
    "Release",
    "frame 11",
    "frame 12",
    "frame 13",
    "frame 14",
    "frame 15",
    0
};
static const char* const g_expected1[] = {   // flees: the guards are called, he runs, the hero brings him back
    "predicate",
    "Alive me = 0",
    "frame 1",
    "IsValid = 0",
    "StartScriptingEntity me handle 4 = 1",
    "EntitySetAsHavingBoundHands me 1",
    "SetIsThingForcePushable me 0",
    "frame 2",
    "GetNearestWithDefName me 'REGION_EXIT_POINT'",
    "ClearCommands",
    "IsAlive exit = 1",
    "frame 3",
    "Over me leader 12 = 1",
    "AddNewConversation leader 0 0 = 1",
    "AddPersonToConversation 1 hero",
    "AddLineToConversation 1 'TEXT_QST_030_GUARD_PRISONER_ESCAPING' 0 leader hero",
    "entity +29 = 1",
    "frame 4",
    "IsPerformingScriptTask = 1",
    "Under me exit 1.5 = 0",
    "Under me hero 3 = 0",
    "frame 5",
    "IsPerformingScriptTask = 1",
    "Under me exit 1.5 = 0",
    "Under me hero 3 = 0",
    "frame 6",
    "IsPerformingScriptTask = 1",
    "Under me exit 1.5 = 0",
    "Under me hero 3 = 1",
    "ClearCommands",
    "FollowThing leader 1 1",
    "AddNewConversation me 0 0 = 2",
    "AddLineToConversation 2 'TEXT_QST_030_PRISONER_RETURNING' 0 me hero",
    "entity +28 = 1",
    "entity +29 = 0",
    "frame 7",
    "IsPerformingScriptTask = 1",
    "Under me exit 1.5 = 0",
    "Under me hero 3 = 1",
    "Over me hero 4 = 0",
    "frame 8",
    "IsPerformingScriptTask = 1",
    "Under me exit 1.5 = 0",
    "Under me hero 3 = 0",
    "Over me hero 4 = 1",
    "ClearCommands",
    "entity +28 = 0",
    "frame 9",
    "Over me leader 12 = 0",
    "IsPerformingScriptTask = 1",
    "Under me exit 1.5 = 0",
    "Under me hero 3 = 0",
    "frame 10",
    "Over me leader 12 = 0",
    "IsPerformingScriptTask = 0",
    "MoveToPosition exit 0 0 0 1",
    "script +58 = 1",
    "frame 11",
    "Over me leader 12 = 0",
    "IsPerformingScriptTask = 0",
    "MoveToPosition exit 0 0 0 1",
    "ClearCommands",
    "ClearCommands",
    "IsValid = 1",
    "Release",
    "frame 12",
    "frame 13",
    0
};
static const char* const g_expected2[] = {   // flees and gets away
    "predicate",
    "Alive me = 0",
    "frame 1",
    "IsValid = 0",
    "StartScriptingEntity me handle 4 = 1",
    "EntitySetAsHavingBoundHands me 1",
    "SetIsThingForcePushable me 0",
    "frame 2",
    "GetNearestWithDefName me 'REGION_EXIT_POINT'",
    "ClearCommands",
    "IsAlive exit = 1",
    "frame 3",
    "Over me leader 12 = 0",
    "IsPerformingScriptTask = 1",
    "Under me exit 1.5 = 1",
    "FadeOutAndKillEntity me 0.5 1 1",
    "Pause 10",
    "script +9c is 'TEXT_QST_030_FAILURE_PRISONER_ESCAPED'",
    "script +4b = 1",
    "script +57 = 1",
    "frame 4",
    "Over me leader 12 = 0",
    "IsPerformingScriptTask = 1",
    "Under me exit 1.5 = 1",
    "FadeOutAndKillEntity me 0.5 1 1",
    "Pause 10",
    "script +9c is 'TEXT_QST_030_FAILURE_PRISONER_ESCAPED'",
    "ClearCommands",
    "ClearCommands",
    "IsValid = 1",
    "Release",
    "frame 5",
    "frame 6",
    0
};
static const char* const g_expected3[] = {   // no way out: the exit has the name NoQuestRoute
    "predicate",
    "Alive me = 0",
    "frame 1",
    "IsValid = 0",
    "StartScriptingEntity me handle 4 = 1",
    "EntitySetAsHavingBoundHands me 1",
    "SetIsThingForcePushable me 0",
    "frame 2",
    "GetNearestWithDefName me 'REGION_EXIT_POINT'",
    "ClearCommands",
    "IsAlive exit = 1",
    "frame 3",
    "ClearCommands",
    "ClearCommands",
    "IsValid = 1",
    "Release",
    "frame 4",
    "frame 5",
    0
};
static void Reset(int scene)
{
    std::memset(g_entity, 0, sizeof(g_entity)); std::memset(g_parent, 0, sizeof(g_parent)); g_lines = g_strings = g_threads = g_asked = g_stopAt = g_stopFrame = g_frame = g_startAt = g_numbers = g_facts = 0; g_owners[0] = 5; g_handle[0] = 5; g_exitName = "exit"; g_scene = scene;
    g_entity[1] = (unsigned long)g_game; Make((void**)(g_entity + 2), "me"); g_entity[5] = (unsigned long)g_parent; Make((void**)(g_parent + 0x1a), "leader");
    switch (scene) {
    case 0: Fact("IsAlive exit"); g_startAt = 2; g_stopFrame = 15; break;
    case 1: Fact("IsAlive exit"); Set(0x49, 1); Set(0x5c, 5); g_dist[0] = 3.5f; g_dist[1] = 20.0f; g_dist[2] = 13.0f; g_stopFrame = 13; break;
    case 2: Fact("IsAlive exit"); Fact("IsPerformingScriptTask"); Set(0x49, 1); Set(0x5c, 5); g_dist[0] = 30.0f; g_dist[1] = 1.0f; g_dist[2] = 9.0f; g_stopFrame = 6; break;
    case 3: Fact("IsAlive exit"); g_exitName = "NoQuestRoute"; Set(0x49, 1); Set(0x5c, 5); g_stopFrame = 5; break;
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
int main()
{
    for (int i = 0; i < 920; ++i) g_slots[i] = (void*)Never; for (int j = 0; j < 90; ++j) g_thingSlots[j] = g_implSlots[j] = (void*)Never;
    g_slots[7] = (void*)NewScriptFrame; g_slots[8] = (void*)StartScriptingEntity; g_slots[494] = (void*)EntitySetAsHavingBoundHands; g_slots[745] = (void*)SetIsThingForcePushable; g_slots[81] = (void*)GetNearestWithDefName; g_slots[364] = (void*)AddNewConversation; g_slots[365] = (void*)AddPersonToConversation; g_slots[70] = (void*)GetHero; g_slots[366] = (void*)AddLineToConversation; g_slots[376] = (void*)Pause;
    g_implSlots[75] = (void*)ThingIsAlive; g_thingSlots[75] = (void*)OfIsAlive; g_implSlots[1] = (void*)ThingGetName; g_implSlots[6] = (void*)ThingGetPos;
    Run(0, g_expected0);
    Run(1, g_expected1);
    Run(2, g_expected2);
    Run(3, g_expected3);
    g_strings = 1;
    std::printf(g_failed ? "00d71b30_TEST FAIL\n" : "00d71b30_TEST PASS\n");
    return g_failed != 0;
}
