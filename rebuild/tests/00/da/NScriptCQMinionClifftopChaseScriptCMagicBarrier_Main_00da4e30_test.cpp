// Behaviour test for 0x00DA4E30 CMagicBarrier::Main: runs the row's own function from the row's object. Every call in its order, every way out, and that every string and owner is given back; an effect has one owner, so its block goes with it. No test reads freed memory.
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
class CQ_MinionClifftopChaseScript { public:  class CMagicBarrier { private: friend struct NScript::Access; virtual void Main(); }; };
struct Access { static void Run(void* entity) { ((CQ_MinionClifftopChaseScript::CMagicBarrier*)entity)->CQ_MinionClifftopChaseScript::CMagicBarrier::Main(); } };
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
void CScriptGameResourceObjectScriptedThingBase::MoveToPosition(const C3DVector& a0, float a1, EScriptEntityMoveType a2, bool a3, bool a4) STUB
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
static int g_effects, g_gone; static const char* g_dead; struct SEffect { void* Info[3]; void** Table; const char* Name; };
// An effect: a block with its name and one owner; the last owner calls the function in the block and gives the block back
static void __fastcall EffectGone(void* data) { ++g_gone; Log("%s gone", ((SEffect*)data)->Name); }
static void* __fastcall CreateEffect(void* self, int, void** out, const CCharString& name, const C3DVector& at, const CCharString& bone, float angle, int a, int b)
{
    CHECK(self == g_game && (const void*)&at == g_place); Look(); ++g_effects; Log("CreateEffect %s '%s' %g %d %d", Text(name), Text(bone), angle, a & 255, b & 255);
    SEffect* e = (SEffect*)::operator new(sizeof(SEffect)); e->Info[0] = (void*)1; e->Info[1] = (void*)EffectGone; e->Info[2] = e; e->Table = g_implSlots; e->Name = Text(name); out[0] = g_thingSlots; out[1] = &e->Table; out[2] = e; return out;
}
static bool Dead(const char* name) { return g_dead && std::strstr(g_dead, name + 4) != 0; }                                      // the names begin with NEW_
static bool __fastcall ImplIsAlive(SImpl* self, int) { bool r = !Dead(self->Name); Log("%s alive = %d", self->Name, r); return r; }
static bool __fastcall ThingIsAlive(const CScriptThing* self, int) { bool r = !Dead(Name(*self)); Log("%s asked, alive = %d", Name(*self), r); return r; }                 // through the table of the thing
static float __fastcall ImplGetAngleXY(SImpl* self, int) { float r = !std::strcmp(self->Name, "NEW_RED_FORCEFIELD_01") ? 15.0f : 25.0f; Log("%s angle", self->Name); return r; }
static void __fastcall EntitySetFacingAngle(void* self, int, const CScriptThing& thing, float angle, int now) { CHECK(self == g_game); Look(); Log("EntitySetFacingAngle %s %g %d", Name(thing), angle, now & 255); }
static void __fastcall RemoveThing(void* self, int, const CScriptThing& thing, int a, int b) { CHECK(self == g_game); Look(); Log("RemoveThing %s %d %d", Name(thing), a & 255, b & 255); }
static void __fastcall GuildMaster(void* self, int, const CCharString& text, const CCharString& more, int a, int b) { CHECK(self == g_game); Look(); Log("GuildMaster %s '%s' %d %d", Text(text), Text(more), a & 255, b & 255); }
void CScriptGameResourceObjectScriptedThingBase::PlayCombatAnimation(const CCharString& name, bool a, bool b, bool c, bool d, bool e, bool f) STUB
bool CScriptGameResourceObjectScriptedThingBase::IsPerformingScriptTask() const STUBR(0)
// The game interface: a table of 920 functions, only the ones named here may be called
static void EachFrame();
static void __fastcall NewScriptFrame(void* self, int) { CHECK(self == g_game); Look(); Log("frame %d", ++g_frame); if (g_frame > 60) Unexpected(__LINE__); EachFrame(); }
static void EachFrame()
{
    switch (100 * g_scene + g_frame) {
    case 3: g_dead = "RED_FORCEFIELD_01"; break;                                                                       // one half gone is not enough
    case 4: g_dead = "RED_FORCEFIELD_01 RED_FORCEFIELD_02"; break;                                                     // both are gone: two new ones
    case 5: g_dead = "RED_FORCEFIELD_IDLE_02"; break;
    case 6: g_dead = "RED_FORCEFIELD_IDLE_01 RED_FORCEFIELD_IDLE_02"; break;
    case 7: g_dead = 0; break;
    case 8: Set(0x4c, 1); break;                                                                                       // the minion that keeps the field is dead
    default: break;
    }
}
static const char* const g_expected0[] = {   // two new halves twice, then the field is opened
    "predicate",
    "alive me",
    "frame 1",
    "CreateEffect NEW_RED_FORCEFIELD_01 '' 0 0 0",
    "CreateEffect NEW_RED_FORCEFIELD_02 '' 0 0 0",
    "NEW_RED_FORCEFIELD_01 alive = 1",
    "NEW_RED_FORCEFIELD_02 alive = 1",
    "NEW_RED_FORCEFIELD_01 angle",
    "EntitySetFacingAngle NEW_RED_FORCEFIELD_01 105 1",
    "NEW_RED_FORCEFIELD_02 angle",
    "EntitySetFacingAngle NEW_RED_FORCEFIELD_02 115 1",
    "frame 2",
    "NEW_RED_FORCEFIELD_01 asked, alive = 1",
    "frame 3",
    "NEW_RED_FORCEFIELD_01 asked, alive = 0",
    "NEW_RED_FORCEFIELD_02 asked, alive = 1",
    "frame 4",
    "NEW_RED_FORCEFIELD_01 asked, alive = 0",
    "NEW_RED_FORCEFIELD_02 asked, alive = 0",
    "CreateEffect NEW_RED_FORCEFIELD_IDLE_01 '' 0 0 0",
    "NEW_RED_FORCEFIELD_01 gone",
    "CreateEffect NEW_RED_FORCEFIELD_IDLE_02 '' 0 0 0",
    "NEW_RED_FORCEFIELD_02 gone",
    "frame 5",
    "NEW_RED_FORCEFIELD_IDLE_01 asked, alive = 1",
    "frame 6",
    "NEW_RED_FORCEFIELD_IDLE_01 asked, alive = 0",
    "NEW_RED_FORCEFIELD_IDLE_02 asked, alive = 0",
    "CreateEffect NEW_RED_FORCEFIELD_IDLE_01 '' 0 0 0",
    "NEW_RED_FORCEFIELD_IDLE_01 gone",
    "CreateEffect NEW_RED_FORCEFIELD_IDLE_02 '' 0 0 0",
    "NEW_RED_FORCEFIELD_IDLE_02 gone",
    "frame 7",
    "NEW_RED_FORCEFIELD_IDLE_01 asked, alive = 1",
    "frame 8",
    "NEW_RED_FORCEFIELD_IDLE_01 asked, alive = 1",
    "RemoveThing NEW_RED_FORCEFIELD_IDLE_01 0 1",
    "RemoveThing NEW_RED_FORCEFIELD_IDLE_02 0 1",
    "CreateEffect NEW_RED_FORCEFIELD_IDLE_01_OFF '' 0 0 0",
    "NEW_RED_FORCEFIELD_IDLE_01_OFF gone",
    "CreateEffect NEW_RED_FORCEFIELD_IDLE_02_OFF '' 0 0 0",
    "NEW_RED_FORCEFIELD_IDLE_02_OFF gone",
    "GuildMaster TEXT_QST_045_GUILDMASTER_UNLOCKED_BARRIER '' 1 1",
    "RemoveThing me 0 1",
    "NEW_RED_FORCEFIELD_IDLE_02 gone",
    "NEW_RED_FORCEFIELD_IDLE_01 gone",
    0
};
static const char* const g_expected1[] = {   // the first half is dead at the start, the field is open
    "predicate",
    "alive me",
    "frame 1",
    "CreateEffect NEW_RED_FORCEFIELD_01 '' 0 0 0",
    "CreateEffect NEW_RED_FORCEFIELD_02 '' 0 0 0",
    "NEW_RED_FORCEFIELD_01 alive = 0",
    "RemoveThing NEW_RED_FORCEFIELD_01 0 1",
    "RemoveThing NEW_RED_FORCEFIELD_02 0 1",
    "CreateEffect NEW_RED_FORCEFIELD_IDLE_01_OFF '' 0 0 0",
    "NEW_RED_FORCEFIELD_IDLE_01_OFF gone",
    "CreateEffect NEW_RED_FORCEFIELD_IDLE_02_OFF '' 0 0 0",
    "NEW_RED_FORCEFIELD_IDLE_02_OFF gone",
    "GuildMaster TEXT_QST_045_GUILDMASTER_UNLOCKED_BARRIER '' 1 1",
    "RemoveThing me 0 1",
    "NEW_RED_FORCEFIELD_02 gone",
    "NEW_RED_FORCEFIELD_01 gone",
    0
};
static const char* const g_expected2[] = {   // the second half is dead at the start, the field is open
    "predicate",
    "alive me",
    "frame 1",
    "CreateEffect NEW_RED_FORCEFIELD_01 '' 0 0 0",
    "CreateEffect NEW_RED_FORCEFIELD_02 '' 0 0 0",
    "NEW_RED_FORCEFIELD_01 alive = 1",
    "NEW_RED_FORCEFIELD_02 alive = 0",
    "RemoveThing NEW_RED_FORCEFIELD_01 0 1",
    "RemoveThing NEW_RED_FORCEFIELD_02 0 1",
    "CreateEffect NEW_RED_FORCEFIELD_IDLE_01_OFF '' 0 0 0",
    "NEW_RED_FORCEFIELD_IDLE_01_OFF gone",
    "CreateEffect NEW_RED_FORCEFIELD_IDLE_02_OFF '' 0 0 0",
    "NEW_RED_FORCEFIELD_IDLE_02_OFF gone",
    "GuildMaster TEXT_QST_045_GUILDMASTER_UNLOCKED_BARRIER '' 1 1",
    "RemoveThing me 0 1",
    "NEW_RED_FORCEFIELD_02 gone",
    "NEW_RED_FORCEFIELD_01 gone",
    0
};
static void Reset(int scene)
{
    std::memset(g_entity, 0, sizeof(g_entity)); std::memset(g_script, 0, sizeof(g_script)); g_lines = g_strings = g_threads = g_asked = g_stopAt = g_stopFrame = g_frame = g_lamp = g_talking = g_conversations = g_blocks = g_noMemory = 0; g_health = 0.0f; g_yes = 0; g_owners[0] = 5; g_scene = scene;
    g_script[16] = (unsigned long)g_game; g_entity[1] = (unsigned long)g_game; Make((void**)(g_entity + 2), "me"); g_entity[5] = (unsigned long)g_script; g_objects = g_startAt = g_effects = g_gone = 0; g_dead = 0; g_handle[0] = 5;
    switch (scene) {
    case 0: break;                                                                                                     // the whole course, to its own end
    case 1: g_dead = "RED_FORCEFIELD_01"; Set(0x4c, 1); break;                                                          // the first half is dead: no turning; the field is open already
    case 2: g_dead = "RED_FORCEFIELD_02"; Set(0x4c, 1); break;
    }
    std::memcpy(g_scriptWas, g_script, sizeof(g_script)); std::memcpy(g_entityWas, g_entity, sizeof(g_entity));
}
static void Gone() { CHECK(g_blocks == g_threads && g_strings == 2 * g_threads && g_owners[0] == 5 && g_objects == 0 && g_handle[0] == 5 && g_gone == g_effects); }      // what is left belongs to the threads
static void Run(int scene, const char* const* expected)
{
    static char all[200][160]; int lines = 0; while (expected[lines]) ++lines;
    Reset(scene); NScript::Access::Run(g_entity); Look(); Gone(); int questions = g_asked;
    CHECK(g_lines == lines); bool same = g_lines == lines; for (int n = 0; n < g_lines && n < lines; ++n) if (std::strcmp(g_log[n], expected[n])) { ++g_failed; same = false; }
    if (!same) { for (int m = 0; m < g_lines; ++m) std::printf("LOG x|%s\n", g_log[m]); std::printf("LOG x|=\n"); }
    int whole = g_lines; std::memcpy(all, g_log, sizeof(all));
    for (int k = 1; k <= questions; ++k) {                                                                      // every way out
        Reset(scene); g_stopAt = k; NScript::Access::Run(g_entity); Look(); CHECK(g_asked == k && g_lines <= whole + 2); Gone();
        for (int j = 0; j < g_lines; ++j) CHECK(!std::strcmp(all[j], g_log[j]) || (j >= g_lines - 2 && std::strstr(g_log[j], " gone") != 0));     // on the way out both effects go
    }
}
int main()
{
    for (int i = 0; i < 920; ++i) g_slots[i] = (void*)Never; for (int j = 0; j < 90; ++j) g_thingSlots[j] = g_implSlots[j] = (void*)Never;
    g_slots[7] = (void*)NewScriptFrame; g_slots[8] = (void*)StartScriptingEntity; g_slots[100] = (void*)CreateEffect; g_slots[108] = (void*)RemoveThing; g_slots[274] = (void*)GuildMaster; g_slots[474] = (void*)EntitySetFacingAngle; g_thingSlots[6] = (void*)ThingGetPos; g_thingSlots[75] = (void*)ThingIsAlive; g_implSlots[10] = (void*)ImplGetAngleXY; g_implSlots[75] = (void*)ImplIsAlive;
    Run(0, g_expected0);
    Run(1, g_expected1);
    Run(2, g_expected2);
    std::printf(g_failed ? "00da4e30_TEST FAIL\n" : "00da4e30_TEST PASS\n");
    return g_failed != 0;
}
