// Behaviour test for 0x00E1BC70 CInitialScreamerPoint::Main: runs the row's own function on a frame clock: the hero comes and goes, a screamer is made at each visit, and the script is stopped at every frame.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CEntityScriptBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CIsThingAlive.h"
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/fable_script_def_global.h"
#include "engine/fable_script_distance.h"
static int g_failed = 0;
#define CHECK(c) do { if (!(c)) { ++g_failed; std::printf("check failed at line %d\n", __LINE__); } } while (0)
static void Unexpected(int line) { std::printf("unexpected call, line %d\n", line); std::exit(1); }
#define STUB { Unexpected(__LINE__); }
#define STUBR(x) { Unexpected(__LINE__); return x; }
static int g_strings = 0;
CCharString::CCharString(const char* text, long) { ++g_strings; *(const void**)this = text; }
CCharString::~CCharString() { --g_strings; }
// The game interface: a table of 920 functions, only the ones named here may be called
static void __fastcall Never() { Unexpected(__LINE__); }
static void* g_slots[920]; static void* g_game[1] = { g_slots };
static void ClearSlots() { for (int i = 0; i < 920; ++i) g_slots[i] = (void*)Never; }
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
// One run of the script: the frame clock goes on in NewScriptFrame, the script ends when g_frame reaches g_stopAt
static int g_frame, g_stopAt, g_predicates, g_things, g_objects; static void* g_entity[8]; static unsigned char g_script[0x80]; static int g_hero, g_impl[4];
bool CEntityScriptBase::IsActiveThreadTerminating() const { CHECK((void*)this == g_entity); return g_frame >= g_stopAt; }
void CEntityScriptBase::SetPredicate(const NScript::CPredicateBase&) { ++g_predicates; CHECK((void*)this == g_entity && g_things == 1); }
CScriptThing::CScriptThing(const CScriptThing& other) : PImp((CScriptThing*)0) { ++g_things; CHECK((const void*)&other == g_entity + 2); }
CScriptThing::~CScriptThing() { --g_things; }
bool NScript::CIsThingAlive::operator()() const STUBR(false)
NScript::CPredicateBase* NScript::CIsThingAlive::Clone() const STUBR(0)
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
bool CScriptThing::IsNull() const STUBR(0)
bool CScriptThing::IsEqualTo(const CScriptThing& a0) const STUBR(0)

// the bases and the virtual functions of the handle; its constructor and destructor are the copies in the row's object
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
CBaseObject::CBaseObject() { ++g_objects; }
CBaseObject::~CBaseObject() { --g_objects; }
void CBaseObject::Validate() const STUB
static int g_made, g_attacks, g_bornAt, g_most; static C3DVector g_where; static void* g_implTable[79]; static void* g_screamer[3] = { g_implTable, 0, 0 };
static bool Near() { int t = g_frame % 10; return t >= 3 && t < 6; }
static void __fastcall NewScriptFrame(void*, int) { ++g_frame; if (g_frame == 26) g_script[0x4f] = 1; }
static void* __fastcall GetHero(void*, int) { return &g_hero; }
static const C3DVector* __fastcall GetPos(void*, int) { return &g_where; }
static bool __fastcall ImplAlive(void*, int) { return g_frame < g_bornAt + 2; }
static void* __fastcall CreateCreature(void*, int, void** result, const CCharString& kind, const C3DVector& at, const CCharString& name, int flag)
{
    ++g_made; ++g_things; g_bornAt = g_frame; CHECK(Near() && (flag & 0xff) == 1 && &at == &g_where && g_strings == 2 && *(long*)(g_script + 0x54) < 3);
    CHECK(!std::strcmp(*(const char* const*)&kind, "CREATURE_SCREAMER_01") && !std::strcmp(*(const char* const*)&name, "SpawnedScreamer"));
    result[0] = g_implTable; result[1] = g_screamer; result[2] = 0; return result;
}
static void __fastcall GiveTarget(void*, int, void** thing, void* target) { ++g_attacks; CHECK(thing[1] == g_screamer && target == &g_hero); }
bool __fastcall IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance) { CHECK((void*)&a == &g_hero && (const void*)&b == g_entity + 2 && distance == 20.0f); return Near(); }
bool __fastcall IsDistanceBetweenThingsOver(const CScriptThing& a, const CScriptThing& b, float distance) { CHECK((void*)&a == &g_hero && (const void*)&b == g_entity + 2 && distance == 20.0f); return !Near(); }
namespace NScript { struct Access; class CQ_WizardBattleScript { public: class CInitialScreamerPoint { friend struct NScript::Access; virtual void Main(); }; };
struct Access { static void Run(void* entity) { ((CQ_WizardBattleScript::CInitialScreamerPoint*)entity)->CQ_WizardBattleScript::CInitialScreamerPoint::Main(); } }; }
static void Run(int stop, long alive)
{
    static void* me[79]; me[6] = (void*)GetPos; g_implTable[75] = (void*)ImplAlive; std::memset(g_script, 0, sizeof(g_script)); *(long*)(g_script + 0x54) = alive;
    g_frame = g_predicates = g_things = g_objects = g_made = g_attacks = 0; g_stopAt = stop;
    g_entity[0] = 0; g_entity[1] = g_game; g_entity[2] = me; g_entity[3] = g_entity[4] = 0; g_entity[5] = g_script;
    NScript::Access::Run(g_entity);
    CHECK(g_predicates == 1 && g_things == 0 && g_objects == 0 && g_strings == 0 && g_attacks == g_made);      // whatever ends the script, nothing is left
}
int main()
{
    ClearSlots(); g_slots[7] = (void*)NewScriptFrame; g_slots[70] = (void*)GetHero; g_slots[91] = (void*)CreateCreature; g_slots[451] = (void*)GiveTarget;
    Run(1000, 0);
    CHECK(g_made == 3 && *(long*)(g_script + 0x54) == 0 && g_frame == 26);            // visits at frames 3, 13 and 23
    Run(1000, 3);
    CHECK(g_made == 0 && *(long*)(g_script + 0x54) == 3 && g_frame >= 26);            // three alive already: none is made
    for (int stop = 1; stop < 26; ++stop) {
        Run(stop, 0); CHECK(g_frame == stop);
        CHECK(g_made == (stop > 3) + (stop > 13) + (stop > 23));
        int born = stop > 23 ? 23 : stop > 13 ? 13 : 3; CHECK(*(long*)(g_script + 0x54) == (stop > born && stop <= born + 2));
    }
    std::printf(g_failed ? "00e1bc70_TEST FAIL\n" : "00e1bc70_TEST PASS\n");
    return g_failed;
}
