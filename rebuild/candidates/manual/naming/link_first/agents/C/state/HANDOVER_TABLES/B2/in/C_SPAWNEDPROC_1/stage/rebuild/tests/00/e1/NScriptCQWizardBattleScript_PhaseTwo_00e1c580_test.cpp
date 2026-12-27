// Behaviour test for 0x00E1C580 CQ_WizardBattleScript::PhaseTwo: runs the row's own function from the row's object. Every call in its order, what it writes into the script, each thread it starts (run through the class table in the row's object), a scene without memory, and every way out.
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
// The script and the entity as far as their names go; the row's object has the function
namespace NScript {
class CQ_WizardBattleScript { public: void PhaseTwo(); void MonitorMazePhases(CScriptThing& maze); };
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
bool CScriptBase::IsActiveThreadTerminating() { return Ends(this, g_script); }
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
void CScriptGameResourceObjectScriptedThingBase::Release() { Log("Release"); CHECK(((void**)this)[3] == g_handle); --g_handle[0]; ((void**)this)[2] = ((void**)this)[3] = 0; }
void CScriptGameResourceObjectScriptedThingBase::MoveToPosition(const C3DVector&, float, EScriptEntityMoveType, bool, bool) STUB
static float g_dist; bool __fastcall IsDistanceBetweenThingsOver(const CScriptThing& a, const CScriptThing& b, float distance) { bool r = g_dist > distance; Look(); Log("Over %s %s %g = %d", Name(a), Name(b), distance, r); return r; }
static int g_random, g_alive; extern "C" int __cdecl rand() { return g_random; }
static bool __fastcall ThingIsAlive(void**, int) { return g_alive != 0; }
static bool __fastcall ThingMsgIsHitBy(const CScriptThing* self, int, const CCharString& who) { char s[120]; std::sprintf(s, "MsgIsHitBy %s %s", Name(*self), Text(who)); bool r = g_yes && !std::strcmp(g_yes, s); Log("%s = %d", s, r); return r; }
static bool __fastcall ThingMsgIsHitBySpecialAbilityFrom(const CScriptThing* self, int, int what, const CCharString& who) { char s[120]; std::sprintf(s, "MsgIsHitBySpecialAbilityFrom %s %d %s", Name(*self), what, Text(who)); bool r = g_yes && !std::strcmp(g_yes, s); Log("%s = %d", s, r); return r; }
static bool __fastcall ThingMsgIsHitByAnySpecialAbilityFrom(const CScriptThing* self, int, const CCharString& who) { char s[120]; std::sprintf(s, "MsgIsHitByAnySpecialAbilityFrom %s %s", Name(*self), Text(who)); bool r = g_yes && !std::strcmp(g_yes, s); Log("%s = %d", s, r); return r; }
void NScript::CQ_WizardBattleScript::MonitorMazePhases(CScriptThing& maze) { CHECK((void*)this == g_script); CHECK((void*)&maze == g_script + 0x5c / 4); Log("MonitorMazePhases %s", Name(maze)); }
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
// A thread: function, script and argument behind the shared part; it is run through slot 4 of its table
void CScriptBase::AddSpawnedFunction(CSpawnedFuncBase* thread, const CCharString& region)
{
    CHECK((void*)this == g_script); Look(); if (!thread) { CHECK(g_noMemory); Log("spawn nothing"); return; }
    ++g_threads; CHECK(((void**)thread)[0x38 / 4] == g_script); Log("spawn %s %d '%s'", Text(thread->Name), (int)thread->ID, Text(region));
    CHECK(!thread->StopRunning); thread->SuspendableProcess(); CHECK(thread->StopRunning);
}
// The game interface: a table of 920 functions, only the ones named here may be called
static void __fastcall GiveThingBestEnemyTarget(void* self, int, const CScriptThing& a, const CScriptThing& b) { CHECK(self == g_game); Look(); Log("GiveThingBestEnemyTarget %s %s", Name(a), Name(b));  }
static void* __fastcall GetHero(void* self, int) { CHECK(self == g_game); return Hero(); }
static long __fastcall AddQuestInfoBarHealth(void* self, int, const CScriptThing& a, const unsigned long& b, const CCharString& c, float d) { CHECK(self == g_game); Look(); Log("AddQuestInfoBarHealth %s %08lx %s %g", Name(a), b, Text(c), d); return 71; }
static void __fastcall EntitySetAsKillable(void* self, int, const CScriptThing& a, int b, int c) { CHECK(self == g_game); Look(); Log("EntitySetAsKillable %s %d %d", Name(a), b & 255, c & 255);  }
static float __fastcall GetHealth(void* self, int, const CScriptThing& a) { CHECK(self == g_game); Look(); Log("GetHealth %s = %g", Name(a), g_health); return g_health; }
static void EachFrame();
static void __fastcall NewScriptFrame(void* self, int) { CHECK(self == g_game); Look(); Log("frame %d", ++g_frame); if (g_frame > 60) Unexpected(__LINE__); EachFrame(); }
static bool __fastcall IsConversationActive(void* self, int, long a) { CHECK(self == g_game); Look(); Log("IsConversationActive %d = %d", a, g_talking); return g_talking != 0; }
static long __fastcall AddNewConversation(void* self, int, const CScriptThing& a, int b, int c) { CHECK(self == g_game); Look(); Log("AddNewConversation %s %d %d", Name(a), b & 255, c & 255); return 80 + ++g_conversations; }
static void __fastcall AddLineToConversation(void* self, int, long a, const CCharString& b, int c, const CScriptThing& d, const CScriptThing& e) { CHECK(self == g_game); Look(); Log("AddLineToConversation %d %s %d %s %s", a, Text(b), c & 255, Name(d), Name(e));  }
static void EachFrame()
{
    switch (100 * g_scene + g_frame) {
    case 2: g_yes = "MsgIsHitBy maze SCRIPT_NAME_HERO"; g_random = 0; break;
    case 4: g_yes = "MsgIsHitByAnySpecialAbilityFrom maze SCRIPT_NAME_HERO"; g_talking = 1; break;
    case 6: g_yes = 0; g_dist = 31.0f; g_talking = 0; break;
    case 8: g_random = 7; break;
    case 10: g_talking = 1; g_random = 200; break;
    case 12: g_dist = 1.0f; g_talking = 0; break;
    case 13: g_alive = 0; break;
    case 104: Set(0x4c, 1); break;
    case 202: Set(0x4c, 1); break;
    default: break;
    }
}
static const char* const g_expected0[] = {   // hit, hit by a spell, far away, near, and then Maze is dead
    "spawn MonitorMazePhases 0 ''",
    "MonitorMazePhases maze",
    "GiveThingBestEnemyTarget maze hero",
    "AddQuestInfoBarHealth maze ffff0000 HUD_QUEST_ICON_MAZE 1",
    "EntitySetAsKillable maze 1 1",
    "GetHealth maze = 1",
    "frame 1",
    "frame 2",
    "MsgIsHitBy maze SCRIPT_NAME_HERO = 1",
    "IsConversationActive 0 = 0",
    "AddNewConversation maze 0 0",
    "script +58 = 81",
    "AddLineToConversation 81 TEXT_QST_075_MAZE_TAKE_HIT 0 maze hero",
    "Over hero maze 30 = 0",
    "IsConversationActive 81 = 0",
    "AddNewConversation maze 0 0",
    "script +58 = 82",
    "AddLineToConversation 82 TEXT_QST_075_MAZE_BATTLE_TAUNT 0 maze hero",
    "frame 3",
    "frame 4",
    "MsgIsHitBy maze SCRIPT_NAME_HERO = 0",
    "MsgIsHitByAnySpecialAbilityFrom maze SCRIPT_NAME_HERO = 1",
    "MsgIsHitBySpecialAbilityFrom maze 14 SCRIPT_NAME_HERO = 0",
    "IsConversationActive 82 = 1",
    "Over hero maze 30 = 0",
    "IsConversationActive 82 = 1",
    "frame 5",
    "frame 6",
    "MsgIsHitBy maze SCRIPT_NAME_HERO = 0",
    "MsgIsHitByAnySpecialAbilityFrom maze SCRIPT_NAME_HERO = 0",
    "Over hero maze 30 = 1",
    "IsConversationActive 82 = 0",
    "AddNewConversation maze 0 0",
    "script +58 = 83",
    "AddLineToConversation 83 TEXT_QST_075_MAZE_LOCATION_TAUNT 0 maze hero",
    "frame 7",
    "frame 8",
    "MsgIsHitBy maze SCRIPT_NAME_HERO = 0",
    "MsgIsHitByAnySpecialAbilityFrom maze SCRIPT_NAME_HERO = 0",
    "Over hero maze 30 = 1",
    "frame 9",
    "frame 10",
    "MsgIsHitBy maze SCRIPT_NAME_HERO = 0",
    "MsgIsHitByAnySpecialAbilityFrom maze SCRIPT_NAME_HERO = 0",
    "Over hero maze 30 = 1",
    "IsConversationActive 83 = 1",
    "frame 11",
    "frame 12",
    "MsgIsHitBy maze SCRIPT_NAME_HERO = 0",
    "MsgIsHitByAnySpecialAbilityFrom maze SCRIPT_NAME_HERO = 0",
    "Over hero maze 30 = 0",
    "IsConversationActive 83 = 0",
    "AddNewConversation maze 0 0",
    "script +58 = 84",
    "AddLineToConversation 84 TEXT_QST_075_MAZE_BATTLE_TAUNT 0 maze hero",
    "frame 13",
    "frame 14",
    0
};
static const char* const g_expected1[] = {   // failed
    "spawn MonitorMazePhases 0 ''",
    "MonitorMazePhases maze",
    "GiveThingBestEnemyTarget maze hero",
    "AddQuestInfoBarHealth maze ffff0000 HUD_QUEST_ICON_MAZE 1",
    "EntitySetAsKillable maze 1 1",
    "GetHealth maze = 0",
    "frame 1",
    "frame 2",
    "MsgIsHitBy maze SCRIPT_NAME_HERO = 0",
    "MsgIsHitByAnySpecialAbilityFrom maze SCRIPT_NAME_HERO = 0",
    "Over hero maze 30 = 0",
    "frame 3",
    "frame 4",
    "MsgIsHitBy maze SCRIPT_NAME_HERO = 0",
    "MsgIsHitByAnySpecialAbilityFrom maze SCRIPT_NAME_HERO = 0",
    "Over hero maze 30 = 0",
    0
};
static const char* const g_expected2[] = {   // dead at once, then failed; no memory
    "spawn nothing",
    "GiveThingBestEnemyTarget maze hero",
    "AddQuestInfoBarHealth maze ffff0000 HUD_QUEST_ICON_MAZE 1",
    "EntitySetAsKillable maze 1 1",
    "GetHealth maze = 0",
    "frame 1",
    "frame 2",
    0
};
static void Reset(int scene)
{
    std::memset(g_entity, 0, sizeof(g_entity)); std::memset(g_script, 0, sizeof(g_script)); g_lines = g_strings = g_threads = g_asked = g_stopAt = g_stopFrame = g_frame = g_lamp = g_talking = g_conversations = g_blocks = g_noMemory = 0; g_health = 0.0f; g_yes = 0; g_owners[0] = 5; g_scene = scene;
    g_script[16] = (unsigned long)g_game; g_objects = 0; g_dist = 10.0f; g_random = 1; g_alive = 1; Make((void**)(g_script + 0x5c / 4), "maze"); 
    switch (scene) {
    case 0: g_health = 1.0f; break;
    case 1:  break;
    case 2: g_alive = 0; g_noMemory = 1; break;
    }
    std::memcpy(g_scriptWas, g_script, sizeof(g_script)); std::memcpy(g_entityWas, g_entity, sizeof(g_entity));
}
static void Gone() { CHECK(g_blocks == g_threads && g_strings == 2 * g_threads && g_owners[0] == 5 && g_objects == 0); }      // what is left belongs to the threads
static void Run(int scene, const char* const* expected)
{
    static char all[200][160]; int lines = 0; while (expected[lines]) ++lines;
    Reset(scene); ((NScript::CQ_WizardBattleScript*)g_script)->PhaseTwo(); Look(); Gone(); int questions = g_asked;
    CHECK(g_lines == lines); bool same = g_lines == lines; for (int n = 0; n < g_lines && n < lines; ++n) if (std::strcmp(g_log[n], expected[n])) { ++g_failed; same = false; }
    if (!same) { for (int m = 0; m < g_lines; ++m) std::printf("LOG x|%s\n", g_log[m]); std::printf("LOG x|=\n"); }
    int whole = g_lines; std::memcpy(all, g_log, sizeof(all));
    for (int k = 1; k <= questions; ++k) {                                                                      // every way out
        Reset(scene); g_stopAt = k; ((NScript::CQ_WizardBattleScript*)g_script)->PhaseTwo(); Look(); CHECK(g_asked == k && g_lines <= whole); Gone();
        for (int j = 0; j < g_lines; ++j) CHECK(!std::strcmp(all[j], g_log[j]));
    }
}
int main()
{
    for (int i = 0; i < 920; ++i) g_slots[i] = (void*)Never; for (int j = 0; j < 90; ++j) g_thingSlots[j] = g_implSlots[j] = (void*)Never;
    g_slots[451] = (void*)GiveThingBestEnemyTarget; g_slots[70] = (void*)GetHero; g_slots[325] = (void*)AddQuestInfoBarHealth; g_slots[517] = (void*)EntitySetAsKillable; g_slots[264] = (void*)GetHealth; g_slots[7] = (void*)NewScriptFrame; g_slots[368] = (void*)IsConversationActive; g_slots[364] = (void*)AddNewConversation; g_slots[366] = (void*)AddLineToConversation; g_thingSlots[75] = g_implSlots[75] = (void*)ThingIsAlive; g_thingSlots[21] = (void*)ThingMsgIsHitBy; g_thingSlots[41] = (void*)ThingMsgIsHitBySpecialAbilityFrom; g_thingSlots[42] = (void*)ThingMsgIsHitByAnySpecialAbilityFrom;
    Run(0, g_expected0);
    Run(1, g_expected1);
    Run(2, g_expected2);
    std::printf(g_failed ? "00e1c580_TEST FAIL\n" : "00e1c580_TEST PASS\n");
    return g_failed != 0;
}
