// Behaviour test for 0x00F051D0 CAT_Phase3Guard::Main: runs the row's own function from the row's object. Every call in its order, every way out, and that every owner, handle and string is given back.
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
class CQ_AmbushTradersScript { public:  class CAT_Phase3Guard { private: friend struct NScript::Access; virtual void Main(); }; };
struct Access { static void Run(void* entity) { ((CQ_AmbushTradersScript::CAT_Phase3Guard*)entity)->CQ_AmbushTradersScript::CAT_Phase3Guard::Main(); } };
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
const CCharString& CScriptThing::GetName() const { Unexpected(__LINE__); return *(const CCharString*)0; }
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
static bool g_spyAlive, g_exitAlive, g_near; static const char *g_spy, *g_exit; static unsigned long g_things[3][3]; static unsigned char g_def[0x2000]; CDefPointer<const CScriptDef> pGlobalScriptDef;
// The guards' things live unless they are named so; a thing asks the object behind it, and the bandits of the parent are asked through their own table
static bool __fastcall ImplIsAlive(SImpl* self, int) { bool r = !std::strcmp(self->Name, "spy") ? g_spyAlive : !std::strcmp(self->Name, "exit") ? g_exitAlive : false; Log("%s alive = %d", self->Name, r); return r; }
static bool __fastcall ThingIsAlive(const CScriptThing* self, int) { bool r = std::strcmp(Name(*self), "bandit 2") != 0; Log("%s alive = %d", Name(*self), r); return r; }
static void* __fastcall ImplGetPos(SImpl* self, int) { CHECK(!std::strcmp(self->Name, "exit")); return g_exitPlace; }
static void Empty(void** out) { out[0] = g_thingSlots; out[1] = out[2] = 0; }
static void __fastcall SetWanderCentrePoint(void* self, int, CScriptThing thing, C3DVector at) { CHECK(self == g_game && g_owners[0] == 6); Look(); Log("SetWanderCentrePoint %s %g %g %g", Name(thing), at.X, at.Y, at.Z); }
static void __fastcall SetWanderMinDistance(void* self, int, CScriptThing thing, float to) { CHECK(self == g_game && g_owners[0] == 6); Look(); Log("SetWanderMinDistance %s %g", Name(thing), to); }
static void __fastcall SetWanderMaxDistance(void* self, int, CScriptThing thing, float to) { CHECK(self == g_game && g_owners[0] == 6); Look(); Log("SetWanderMaxDistance %s %g", Name(thing), to); }
static void __fastcall SetScriptingStateGroup(void* self, int, CScriptThing thing, int group) { CHECK(self == g_game && g_owners[0] == 6); Look(); Log("SetScriptingStateGroup %s %d", Name(thing), group); }
static void* __fastcall GetThingWithScriptName(void* self, int, void** out, const CCharString& name) { CHECK(self == g_game); Look(); Log("GetThingWithScriptName %s", Text(name)); if (g_spy) Give(out, g_spy); else Empty(out); return out; }
static void* __fastcall GetNearestWithDefName(void* self, int, void** out, const CScriptThing& to, const CCharString& name) { CHECK(self == g_game); Look(); Log("GetNearestWithDefName %s %s", Name(to), Text(name)); if (g_exit) Give(out, g_exit); else Empty(out); return out; }
static void* __fastcall GetHero(void* self, int) { CHECK(self == g_game); Look(); Log("GetHero"); return Hero(); }
static void __fastcall SetAsEnemy(void* self, int, const CScriptThing& a, const CScriptThing& b) { CHECK(self == g_game); Look(); Log("enemy %s of %s", Name(a), Name(b)); }
static void __fastcall SetAsAlly(void* self, int, const CScriptThing& a, const CScriptThing& b) { CHECK(self == g_game); Look(); Log("ally %s of %s", Name(a), Name(b)); }
static void __fastcall MiniMapAddMarker(void* self, int, const CScriptThing& a, const CCharString& name) { CHECK(self == g_game); Look(); Log("MiniMapAddMarker %s %s", Name(a), Text(name)); }
bool __fastcall IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance) { Look(); Log("%s to %s under %g = %d", Name(a), Name(b), distance, g_near); return g_near; }
void __fastcall FadeOutAndKillEntity(const CScriptThing& a, float seconds, bool b, bool c) { Look(); Log("FadeOutAndKillEntity %s %g %d %d", Name(a), seconds, b, c); }
void CScriptGameResourceObjectScriptedThingBase::MoveToPosition(const C3DVector& to, float a, EScriptEntityMoveType b, bool c, bool d) { CHECK(((void**)this)[3] == g_handle && &to.X == g_exitPlace); Look(); Log("MoveToPosition %g %g %g, %g %d %d %d", to.X, to.Y, to.Z, a, (int)b, c, d); }
void CScriptGameResourceObjectScriptedThingBase::PlayCombatAnimation(const CCharString& name, bool a, bool b, bool c, bool d, bool e, bool f) STUB
bool CScriptGameResourceObjectScriptedThingBase::IsPerformingScriptTask() const STUBR(0)
// The game interface: a table of 920 functions, only the ones named here may be called
static void EachFrame();
static void __fastcall NewScriptFrame(void* self, int) { CHECK(self == g_game); Look(); Log("frame %d", ++g_frame); if (g_frame > 60) Unexpected(__LINE__); EachFrame(); }
static void EachFrame()
{
    switch (100 * g_scene + g_frame) {
    case 4: Set(0x48, 1); break;                                                                                   // the quest has failed
    case 8: g_near = true; break;
    case 102: Set(0x49, 1); break;                                                                                 // the quest is over
    default: break;
    }
}
static const char* const g_expected0[] = {   // the whole course: the quest fails, scripting comes late, the walk to the way out, then idle until the end
    "predicate",
    "alive me",
    "frame 1",
    "SetWanderCentrePoint me 10 20 30",
    "SetWanderMinDistance me 0",
    "SetWanderMaxDistance me 7.5",
    "SetScriptingStateGroup me 4",
    "GetThingWithScriptName AT_ConvoySpy",
    "bandit 1 alive = 1",
    "spy alive = 1",
    "ally spy of bandit 1",
    "ally bandit 1 of spy",
    "bandit 2 alive = 0",
    "bandit 3 alive = 1",
    "spy alive = 1",
    "ally spy of bandit 3",
    "ally bandit 3 of spy",
    "spy alive = 1",
    "enemy me of spy",
    "enemy spy of me",
    "GetHero",
    "enemy me of hero",
    "GetHero",
    "enemy hero of me",
    "MiniMapAddMarker me HUD_ORB_RED_SMALL",
    "frame 2",
    "frame 3",
    "frame 4",
    "StartScriptingEntity me 4 = 0",
    "frame 5",
    "StartScriptingEntity me 4 = 0",
    "frame 6",
    "StartScriptingEntity me 4 = 1",
    "GetNearestWithDefName me REGION_EXIT_POINT",
    "exit alive = 1",
    "MoveToPosition 1 2 3, 1 1 0 1",
    "me to exit under 2 = 0",
    "frame 7",
    "me to exit under 2 = 0",
    "frame 8",
    "me to exit under 2 = 1",
    "FadeOutAndKillEntity me 1 1 1",
    "frame 9",
    "frame 10",
    "frame 11",
    0
};
static const char* const g_expected1[] = {   // no spy, no bandits, no way out of the region
    "predicate",
    "alive me",
    "frame 1",
    "SetWanderCentrePoint me 10 20 30",
    "SetWanderMinDistance me 0",
    "SetWanderMaxDistance me 7.5",
    "SetScriptingStateGroup me 4",
    "GetThingWithScriptName AT_ConvoySpy",
    "GetHero",
    "enemy me of hero",
    "GetHero",
    "enemy hero of me",
    "MiniMapAddMarker me HUD_ORB_RED_SMALL",
    "frame 2",
    "StartScriptingEntity me 4 = 1",
    "GetNearestWithDefName me REGION_EXIT_POINT",
    "frame 3",
    "frame 4",
    "frame 5",
    0
};
static const char* const g_expected2[] = {   // the spy is dead and the quest has failed before
    "predicate",
    "alive me",
    "frame 1",
    "SetWanderCentrePoint me 10 20 30",
    "SetWanderMinDistance me 0",
    "SetWanderMaxDistance me 7.5",
    "SetScriptingStateGroup me 4",
    "GetThingWithScriptName AT_ConvoySpy",
    "bandit 1 alive = 1",
    "spy alive = 0",
    "bandit 2 alive = 0",
    "bandit 3 alive = 1",
    "spy alive = 0",
    "spy alive = 0",
    "GetHero",
    "enemy me of hero",
    "GetHero",
    "enemy hero of me",
    "MiniMapAddMarker me HUD_ORB_RED_SMALL",
    "StartScriptingEntity me 4 = 1",
    "GetNearestWithDefName me REGION_EXIT_POINT",
    "exit alive = 0",
    "frame 2",
    "frame 3",
    0
};
static const char* const g_expected3[] = {   // the quest is over, and he stands at the way out already
    "predicate",
    "alive me",
    "frame 1",
    "SetWanderCentrePoint me 10 20 30",
    "SetWanderMinDistance me 0",
    "SetWanderMaxDistance me 7.5",
    "SetScriptingStateGroup me 4",
    "GetThingWithScriptName AT_ConvoySpy",
    "bandit 1 alive = 1",
    "spy alive = 1",
    "ally spy of bandit 1",
    "ally bandit 1 of spy",
    "bandit 2 alive = 0",
    "bandit 3 alive = 1",
    "spy alive = 1",
    "ally spy of bandit 3",
    "ally bandit 3 of spy",
    "spy alive = 1",
    "enemy me of spy",
    "enemy spy of me",
    "GetHero",
    "enemy me of hero",
    "GetHero",
    "enemy hero of me",
    "MiniMapAddMarker me HUD_ORB_RED_SMALL",
    "StartScriptingEntity me 4 = 1",
    "GetNearestWithDefName me REGION_EXIT_POINT",
    "exit alive = 1",
    "MoveToPosition 1 2 3, 1 1 0 1",
    "me to exit under 2 = 1",
    "FadeOutAndKillEntity me 1 1 1",
    "frame 2",
    "frame 3",
    0
};
static void Reset(int scene)
{
    std::memset(g_entity, 0, sizeof(g_entity)); std::memset(g_script, 0, sizeof(g_script)); g_lines = g_strings = g_threads = g_asked = g_stopAt = g_stopFrame = g_frame = g_lamp = g_talking = g_conversations = g_blocks = g_noMemory = 0; g_health = 0.0f; g_yes = 0; g_owners[0] = 5; g_scene = scene;
    g_script[16] = (unsigned long)g_game; g_entity[1] = (unsigned long)g_game; Make((void**)(g_entity + 2), "me"); g_entity[5] = (unsigned long)g_script; g_objects = g_startAt = 0; g_spyAlive = g_exitAlive = true; g_near = false; g_spy = "spy"; g_exit = "exit"; for (int g = 0; g < 3; ++g) { static const char* const names[] = { "bandit 1", "bandit 2", "bandit 3" }; Make((void**)g_things[g], names[g]); }
    g_script[0xa8 / 4] = (unsigned long)g_things; g_script[0xac / 4] = g_script[0xb0 / 4] = (unsigned long)(g_things + 3); *(float*)(g_def + 0xa38) = 7.5f; *(const void**)&pGlobalScriptDef = g_def; g_handle[0] = 5;
    switch (scene) {
    case 0: g_startAt = 6; g_stopFrame = 11; break;
    case 1: g_spy = g_exit = 0; g_script[0xac / 4] = (unsigned long)g_things; g_stopFrame = 5; break;                                    // no spy, no bandits, no way out of the region
    case 2: g_spyAlive = g_exitAlive = false; Set(0x48, 1); g_stopFrame = 3; break;                                                      // the spy is dead, the quest has failed before
    case 3: Set(0x49, 1); g_near = true; g_stopFrame = 3; break;                                                                        // at the way out already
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
    g_slots[7] = (void*)NewScriptFrame; g_slots[8] = (void*)StartScriptingEntity; g_slots[70] = (void*)GetHero; g_slots[72] = (void*)GetThingWithScriptName; g_slots[81] = (void*)GetNearestWithDefName; g_slots[350] = (void*)MiniMapAddMarker; g_slots[597] = (void*)SetAsEnemy; g_slots[599] = (void*)SetAsAlly;
    g_slots[763] = (void*)SetWanderCentrePoint; g_slots[766] = (void*)SetWanderMinDistance; g_slots[769] = (void*)SetWanderMaxDistance; g_slots[784] = (void*)SetScriptingStateGroup;
    g_thingSlots[6] = (void*)ThingGetPos; g_thingSlots[75] = (void*)ThingIsAlive; g_implSlots[6] = (void*)ImplGetPos; g_implSlots[75] = (void*)ImplIsAlive;
    Run(0, g_expected0);
    Run(1, g_expected1);
    Run(2, g_expected2);
    Run(3, g_expected3);
    std::printf(g_failed ? "00f051d0_TEST FAIL\n" : "00f051d0_TEST PASS\n");
    return g_failed != 0;
}
