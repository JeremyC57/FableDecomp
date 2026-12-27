// Behaviour test for 0x00D71B30 CHTG_Prisoner::Main: runs the row's own function from the row's object. Every call in its order, every byte written to the script and to the entity, every way out, and that every owner, handle and string is given back.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdarg>
#include <new>
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_PROTECTED_NULLSTRING_PASS32
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_SCRIPT_MOVE_ENUM
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CIsThingAlive.h"
#include "engine/fable_script_def_global.h"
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
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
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

inline CScriptThing::~CScriptThing() { }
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
bool CEntityScriptBase::IsActiveThreadTerminating() const { return Ends(this, g_entity); }
// The handle of the scripted object: made and destroyed once, empty until StartScriptingEntity has filled it
static int g_objects, g_startAt; static long g_handle[3];
CBaseObject::CBaseObject() { ++g_objects; }
CBaseObject::~CBaseObject() { --g_objects; }
void CBaseObject::Validate() const STUB
void CScriptGameResourceObjectScriptedThingBase::SummonerLightningOrbAttackTarget(const CScriptThing& a0) STUB
void CScriptGameResourceObjectScriptedThingBase::FireProjectileWeaponAtTarget(const CScriptThing& a0) STUB
void CScriptGameResourceObjectScriptedThingBase::MoveToThing(const CScriptThing& a0, float a1, EScriptEntityMoveType a2, bool a3, bool a4, bool a5, bool a6) STUB
void CScriptGameResourceObjectScriptedThingBase::FollowPreCalculatedRoute(const CScriptThing& a0, EScriptEntityMoveType a1, bool a2, bool a3) STUB
void CScriptGameResourceObjectScriptedThingBase::StopFollowingThing(const CScriptThing& a0) STUB
bool CScriptGameResourceObjectScriptedThingBase::IsFollowActionRunning(const CScriptThing& a0) const STUBR(0)
void CScriptGameResourceObjectScriptedThingBase::WaitWhilePerformingTasks() STUB
CScriptThing CScriptGameResourceObjectScriptedThingBase::GetScriptThing() const { Unexpected(__LINE__); return GetScriptThing(); }
void CScriptGameResourceObjectScriptedThingBase::Speak(const CScriptThing& a0, unsigned long a1, ETextGroupSelectionMethod a2, bool a3, bool a4, bool a5) STUB
void CScriptGameResourceObjectScriptedThingBase::Speak(const CScriptThing& a0, const char* a1, ETextGroupSelectionMethod a2, bool a3, bool a4, bool a5) STUB
void CScriptGameResourceObjectScriptedThingBase::AskHeroQuestion(const CScriptThing& a0, const char* a1, const CCharString& a2, const CCharString& a3, const CCharString& a4, bool a5, bool a6) STUB
void CScriptGameResourceObjectScriptedThingBase::Converse(const CScriptGameResourceObjectScriptedThingBase& a0, const char* a1) STUB
void CScriptGameResourceObjectScriptedThingBase::PerformExpression(const CScriptThing& a0, const CCharString& a1) STUB
void CScriptGameResourceObjectScriptedThingBase::PlayAnimation(const CCharString& a0, bool a1, bool a2, bool a3, bool a4, bool a5, bool a6, bool a7) STUB
void CScriptGameResourceObjectScriptedThingBase::PlayLoopingAnimation(const CCharString& a0, long a1, bool a2, bool a3, bool a4, bool a5, bool a6, bool a7, bool a8) STUB
void CScriptGameResourceObjectScriptedThingBase::ClearAllActions() STUB
void CScriptGameResourceObjectScriptedThingBase::ClearAllActionsIncludingLoopingAnimations() STUB
void CScriptGameResourceObjectScriptedThingBase::MoveToAndPickUpGenericBox(CScriptThing& a0, EScriptEntityMoveType a1, bool a2) STUB
void CScriptGameResourceObjectScriptedThingBase::DropGenericBox() STUB
void CScriptGameResourceObjectScriptedThingBase::UnsheatheWeapons() STUB
bool CScriptGameResourceObjectScriptedThingBase::IsFollowingThing() const STUBR(0)
void CScriptGameResourceObjectScriptedThingBase::WaitForEntityToFinishPerformingTasks(const CScriptGameResourceObjectScriptedThingBase& a0) STUB
void CScriptGameResourceObjectScriptedThingBase::Wait(float a0) STUB
void CScriptGameResourceObjectScriptedThingBase::Validate() const STUB
bool CScriptGameResourceObjectScriptedThingBase::IsValid() const { return ((void**)this)[3] != 0; }
void CScriptGameResourceObjectScriptedThingBase::Release() { Log("Release"); CHECK(((void**)this)[3] == g_handle); --g_handle[0]; ((void**)this)[2] = ((void**)this)[3] = 0; }
static bool __fastcall StartScriptingEntity(void* self, int, const CScriptThing& a, void** b, int c) { CHECK(self == g_game && !b[2] && !b[3]); bool r = g_frame >= g_startAt; Look(); Log("StartScriptingEntity %s %d = %d", Name(a), c, r); if (r) { ++g_handle[0]; b[2] = b[3] = g_handle; } return r; }
// The predicate: asked and copied through its class table
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
bool NScript::CIsThingAlive::operator()() const { Log("alive %s", Name(Thing)); return true; }
NScript::CPredicateBase* NScript::CIsThingAlive::Clone() const { return new CIsThingAlive(Thing); }
void CEntityScriptBase::SetPredicate(const NScript::CPredicateBase& predicate)
{
    CHECK((void*)this == g_entity); long owners = g_owners[0]; Look(); Log("predicate"); predicate();
    NScript::CPredicateBase* copy = predicate.Clone(); CHECK(g_owners[0] > owners); delete copy; CHECK(g_owners[0] == owners);
}

C3DVector CScriptThing::NullCoord;
static float g_place[3] = { 10.0f, 20.0f, 30.0f }, g_exitPlace[3] = { 1.0f, 2.0f, 3.0f }; static void* __fastcall ThingGetPos(void* self, int) { CHECK(self == g_entity + 2); return g_place; }
CCharString CScriptThing::NullString("");
CScriptThing& CScriptThing::operator=(const CScriptThing& other) { PImp = other.PImp; return *this; }
static bool g_exitAlive, g_leaderFar, g_exitNear, g_heroNear, g_heroFar, g_busy; static const char *g_exit, *g_exitName; static const void* g_exitCell; static int g_talks;
static bool __fastcall ImplIsAlive(SImpl* self, int) { CHECK(!std::strcmp(self->Name, "exit")); Log("exit alive = %d", g_exitAlive); return g_exitAlive; }
static const void* __fastcall ImplGetName(SImpl* self, int) { CHECK(!std::strcmp(self->Name, "exit")); g_exitCell = Str(g_exitName); return &g_exitCell; }
static void* __fastcall ImplGetPos(SImpl* self, int) { CHECK(!std::strcmp(self->Name, "exit")); return g_exitPlace; }
bool CCharString::operator!=(const char* text) const { Log("%s != %s", Text(*this), text); return std::strcmp(Text(*this), text) != 0; }
const CCharString& CCharString::operator=(const char* text) { CHECK((void*)this == (char*)g_script + 0x9c); Look(); Log("ReasonForFailing = %s", text); return *this; }
static void __fastcall BoundHands(void* self, int, CScriptThing& thing, int on) { CHECK(self == g_game); Look(); Log("EntitySetAsHavingBoundHands %s %d", Name(thing), on & 255); }
static void __fastcall Pushable(void* self, int, const CScriptThing& thing, int on) { CHECK(self == g_game); Look(); Log("SetIsThingForcePushable %s %d", Name(thing), on & 255); }
static void* __fastcall GetNearestWithDefName(void* self, int, void** out, const CScriptThing& to, const CCharString& name) { CHECK(self == g_game); Look(); Log("GetNearestWithDefName %s %s", Name(to), Text(name)); if (g_exit) return Give(out, g_exit); out[0] = g_thingSlots; out[1] = out[2] = 0; return out; }
static void* __fastcall GetHero(void* self, int) { CHECK(self == g_game); Look(); Log("GetHero"); return Hero(); }
static long __fastcall AddNewConversation(void* self, int, const CScriptThing& thing, int a, int b) { CHECK(self == g_game); Look(); Log("AddNewConversation %s %d %d = %d", Name(thing), a & 255, b & 255, 40 + ++g_talks); return 40 + g_talks; }
static void __fastcall AddPerson(void* self, int, long talk, const CScriptThing& thing) { CHECK(self == g_game); Look(); Log("AddPersonToConversation %d %s", talk, Name(thing)); }
static void __fastcall AddLine(void* self, int, long talk, const CCharString& text, int a, const CScriptThing& from, const CScriptThing& to) { CHECK(self == g_game); Look(); Log("AddLineToConversation %d %s %d %s to %s", talk, Text(text), a & 255, Name(from), Name(to)); }
static void __fastcall Pause(void* self, int, float seconds) { CHECK(self == g_game); Look(); Log("Pause %g", seconds); }
bool __fastcall IsDistanceBetweenThingsOver(const CScriptThing& a, const CScriptThing& b, float distance) { bool r = !std::strcmp(Name(b), "leader") ? g_leaderFar : g_heroFar; Look(); Log("%s to %s over %g = %d", Name(a), Name(b), distance, r); return r; }
bool __fastcall IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance) { bool r = !std::strcmp(Name(b), "exit") ? g_exitNear : g_heroNear; Look(); Log("%s to %s under %g = %d", Name(a), Name(b), distance, r); return r; }
void __fastcall FadeOutAndKillEntity(const CScriptThing& a, float seconds, bool b, bool c) { Look(); Log("FadeOutAndKillEntity %s %g %d %d", Name(a), seconds, b, c); }
#define HANDLE CHECK(((void* const*)this)[3] == g_handle)
void CScriptGameResourceObjectScriptedThingBase::MoveToPosition(const C3DVector& to, float a, EScriptEntityMoveType b, bool c, bool d) { HANDLE; CHECK(&to.X == g_exitPlace); Look(); Log("MoveToPosition %g %g %g, %g %d %d %d", to.X, to.Y, to.Z, a, (int)b, c, d); }
void CScriptGameResourceObjectScriptedThingBase::FollowThing(const CScriptThing& thing, float a, bool b) { HANDLE; Look(); Log("FollowThing %s %g %d", Name(thing), a, b); }
void CScriptGameResourceObjectScriptedThingBase::ClearCommands() { HANDLE; Look(); Log("ClearCommands"); }
void CScriptGameResourceObjectScriptedThingBase::PlayCombatAnimation(const CCharString& name, bool a, bool b, bool c, bool d, bool e, bool f) STUB
bool CScriptGameResourceObjectScriptedThingBase::IsPerformingScriptTask() const { HANDLE; Look(); Log("IsPerformingScriptTask = %d", g_busy); return g_busy; }
// The game interface: a table of 920 functions, only the ones named here may be called
static void EachFrame();
static void __fastcall NewScriptFrame(void* self, int) { CHECK(self == g_game); Look(); Log("frame %d", ++g_frame); if (g_frame > 60) Unexpected(__LINE__); EachFrame(); }
static void EachFrame()
{
    switch (100 * g_scene + g_frame) {
    case 4: Set(0x49, 1); break;                                                                                       // the party is set up
    case 5: Set(0x5c, 2); break;                                                                                       // follow the leader
    case 7: Set(0x5c, 5); break;                                                                                       // to the way out of the region
    case 9: g_leaderFar = true; break;                                                                                 // the guard calls after him
    case 11: g_busy = true; break;                                                                                     // on his way, nobody near
    case 12: g_heroNear = true; break;                                                                                 // back to the party
    case 13: g_leaderFar = false; break;                                                                               // near the hero again: nothing
    case 14: g_heroNear = false; break;                                                                                // not near and not far: nothing
    case 15: g_heroFar = true; break;                                                                                  // away once more
    case 16: g_exitNear = true; break;                                                                                 // out of the region
    case 17: g_exitNear = false; g_heroNear = true; g_heroFar = false; Set(0x5c, 1); break;                             // back again without a call of the guard
    case 19: Set(0x5c, 7); break;
    case 105: Set(0x5c, 7); break;
    case 205: Set(0x5c, 7); break;
    case 305: Set(0x5c, 2); break;
    case 307: Set(0x5c, 7); break;
    default: break;
    }
}
static const char* const g_expected0[] = {   // the whole course: with the leader, to the way out, back, away again and out of the region
    "predicate",
    "alive me",
    "frame 1",
    "StartScriptingEntity me 4 = 0",
    "frame 2",
    "StartScriptingEntity me 4 = 1",
    "EntitySetAsHavingBoundHands me 1",
    "SetIsThingForcePushable me 0",
    "frame 3",
    "frame 4",
    "frame 5",
    "FollowThing leader 1 1",
    "frame 6",
    "frame 7",
    "frame 8",
    "GetNearestWithDefName me REGION_EXIT_POINT",
    "ClearCommands",
    "exit alive = 1",
    "Road != NoQuestRoute",
    "frame 9",
    "me to leader over 12 = 1",
    "AddNewConversation leader 0 0 = 41",
    "GetHero",
    "AddPersonToConversation 41 hero",
    "GetHero",
    "AddLineToConversation 41 TEXT_QST_030_GUARD_PRISONER_ESCAPING 0 leader to hero",
    "entity +29 = 1",
    "frame 10",
    "IsPerformingScriptTask = 0",
    "MoveToPosition 1 2 3, 0 0 0 1",
    "script +58 = 1",
    "frame 11",
    "IsPerformingScriptTask = 1",
    "me to exit under 1.5 = 0",
    "GetHero",
    "me to hero under 3 = 0",
    "frame 12",
    "IsPerformingScriptTask = 1",
    "me to exit under 1.5 = 0",
    "GetHero",
    "me to hero under 3 = 1",
    "ClearCommands",
    "FollowThing leader 1 1",
    "AddNewConversation me 0 0 = 42",
    "GetHero",
    "AddLineToConversation 42 TEXT_QST_030_PRISONER_RETURNING 0 me to hero",
    "script +58 = 0",
    "entity +28 = 1",
    "entity +29 = 0",
    "frame 13",
    "IsPerformingScriptTask = 1",
    "me to exit under 1.5 = 0",
    "GetHero",
    "me to hero under 3 = 1",
    "GetHero",
    "me to hero over 4 = 0",
    "frame 14",
    "IsPerformingScriptTask = 1",
    "me to exit under 1.5 = 0",
    "GetHero",
    "me to hero under 3 = 0",
    "GetHero",
    "me to hero over 4 = 0",
    "frame 15",
    "IsPerformingScriptTask = 1",
    "me to exit under 1.5 = 0",
    "GetHero",
    "me to hero under 3 = 0",
    "GetHero",
    "me to hero over 4 = 1",
    "ClearCommands",
    "entity +28 = 0",
    "frame 16",
    "me to leader over 12 = 0",
    "IsPerformingScriptTask = 1",
    "me to exit under 1.5 = 1",
    "FadeOutAndKillEntity me 0.5 1 1",
    "script +57 = 1",
    "Pause 10",
    "ReasonForFailing = TEXT_QST_030_FAILURE_PRISONER_ESCAPED",
    "script +4b = 1",
    "frame 17",
    "me to leader over 12 = 0",
    "IsPerformingScriptTask = 1",
    "me to exit under 1.5 = 0",
    "GetHero",
    "me to hero under 3 = 1",
    "ClearCommands",
    "FollowThing leader 1 1",
    "entity +28 = 1",
    "ClearCommands",
    "frame 18",
    "ClearCommands",
    "frame 19",
    "ClearCommands",
    "Release",
    "frame 20",
    "frame 21",
    "frame 22",
    0
};
static const char* const g_expected1[] = {   // no way out of the region
    "predicate",
    "alive me",
    "frame 1",
    "StartScriptingEntity me 4 = 1",
    "EntitySetAsHavingBoundHands me 1",
    "SetIsThingForcePushable me 0",
    "frame 2",
    "GetNearestWithDefName me REGION_EXIT_POINT",
    "ClearCommands",
    "frame 3",
    "GetNearestWithDefName me REGION_EXIT_POINT",
    "ClearCommands",
    "frame 4",
    "GetNearestWithDefName me REGION_EXIT_POINT",
    "ClearCommands",
    "frame 5",
    "ClearCommands",
    "ClearCommands",
    "Release",
    "frame 6",
    "frame 7",
    0
};
static const char* const g_expected2[] = {   // the way out is not for this quest
    "predicate",
    "alive me",
    "frame 1",
    "StartScriptingEntity me 4 = 1",
    "EntitySetAsHavingBoundHands me 1",
    "SetIsThingForcePushable me 0",
    "frame 2",
    "GetNearestWithDefName me REGION_EXIT_POINT",
    "ClearCommands",
    "exit alive = 1",
    "NoQuestRoute != NoQuestRoute",
    "frame 3",
    "GetNearestWithDefName me REGION_EXIT_POINT",
    "ClearCommands",
    "exit alive = 1",
    "NoQuestRoute != NoQuestRoute",
    "frame 4",
    "GetNearestWithDefName me REGION_EXIT_POINT",
    "ClearCommands",
    "exit alive = 1",
    "NoQuestRoute != NoQuestRoute",
    "frame 5",
    "ClearCommands",
    "ClearCommands",
    "Release",
    "frame 6",
    "frame 7",
    0
};
static const char* const g_expected3[] = {   // the quest waits, then he goes with the leader
    "predicate",
    "alive me",
    "frame 1",
    "StartScriptingEntity me 4 = 1",
    "EntitySetAsHavingBoundHands me 1",
    "SetIsThingForcePushable me 0",
    "frame 2",
    "ClearCommands",
    "frame 3",
    "frame 4",
    "frame 5",
    "frame 6",
    "FollowThing leader 1 1",
    "frame 7",
    "ClearCommands",
    "Release",
    "frame 8",
    "frame 9",
    0
};
static void Reset(int scene)
{
    std::memset(g_entity, 0, sizeof(g_entity)); std::memset(g_script, 0, sizeof(g_script)); g_lines = g_strings = g_threads = g_asked = g_stopAt = g_stopFrame = g_frame = g_lamp = g_talking = g_conversations = g_blocks = g_noMemory = 0; g_health = 0.0f; g_yes = 0; g_owners[0] = 5; g_scene = scene;
    g_script[16] = (unsigned long)g_game; g_entity[1] = (unsigned long)g_game; Make((void**)(g_entity + 2), "me"); g_entity[5] = (unsigned long)g_script; g_objects = g_startAt = 0; g_exitAlive = true; g_leaderFar = g_exitNear = g_heroNear = g_heroFar = g_busy = false; g_exit = "exit"; g_exitName = "Road"; g_talks = 0; Make((void**)(g_script + 0x68 / 4), "leader"); g_handle[0] = 5;
    switch (scene) {
    case 0: g_startAt = 2; g_stopFrame = 22; break;
    case 1: Set(0x49, 1); Set(0x5c, 5); g_exit = 0; g_stopFrame = 7; break;                                              // no way out of the region
    case 2: Set(0x49, 1); Set(0x5c, 5); g_exitName = "NoQuestRoute"; g_stopFrame = 7; break;                             // a way out that is not for the quest
    case 3: Set(0x49, 1); g_exitAlive = false; g_stopFrame = 9; break;                                                  // the quest waits, then the leader goes on
    }
    std::memcpy(g_scriptWas, g_script, sizeof(g_script)); std::memcpy(g_entityWas, g_entity, sizeof(g_entity));
}
static void Gone() { CHECK(g_blocks == g_threads && g_strings == 2 * g_threads && g_owners[0] == 5 && g_objects == 0 && g_handle[0] == 5); }      // what is left belongs to the threads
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
    g_slots[7] = (void*)NewScriptFrame; g_slots[8] = (void*)StartScriptingEntity; g_slots[70] = (void*)GetHero; g_slots[81] = (void*)GetNearestWithDefName; g_slots[364] = (void*)AddNewConversation; g_slots[365] = (void*)AddPerson; g_slots[366] = (void*)AddLine; g_slots[376] = (void*)Pause;
    g_slots[494] = (void*)BoundHands; g_slots[745] = (void*)Pushable; g_thingSlots[6] = (void*)ThingGetPos; g_implSlots[1] = (void*)ImplGetName; g_implSlots[6] = (void*)ImplGetPos; g_implSlots[75] = (void*)ImplIsAlive;
    g_strings = 0;
    Run(0, g_expected0);
    Run(1, g_expected1);
    Run(2, g_expected2);
    Run(3, g_expected3);
    std::printf(g_failed ? "00d71b30_TEST FAIL\n" : "00d71b30_TEST PASS\n");
    return g_failed != 0;
}
