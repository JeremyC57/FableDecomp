// Behaviour test for 0x008E4940: CCombatAction_Guildmaster_SpeedUpFollowersRelease::CCombatAction_Guildmaster_SpeedUpFollowersRelease(CThingCreatureBase& creature) -- a combat action of priority 150 with the sound pair SWORD_SWING of the creature
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_MAZE_DEFENSIVE_MELEE_PASS27
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_FRAMEUPDATE
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS
#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#define FABLE_RETAIL_VT_CCOMBATACTION_GUILDMASTER_FOLLOWERSRELEASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_GETTCDRIVER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_PARENTTHING
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_FOCAL
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_CTCBOSS_LIVINGHELPERS
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#include <string.h>
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCRC.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/ThingAlive.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCombatAction_Guildmaster_FollowersRelease.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/NParticleEngine_CParticleUpdateParameters.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CTCBoss.h"
#include "engine/CThingAICreature.h"
#include "engine/NCreatureMode_CModeGuildmasterPowerUpShield.h"
#include "engine/CDateAndTime.h"

static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static unsigned char g_blob[0x400];
static char* g_obj; static char g_log[4096]; static const char* g_last; static bool g_quiet; static const void* g_whole;
static void Log(const char* what, const void* where)            // who ran, and for which offset of the object
{
    g_last = what; if (g_quiet) return;
    unsigned offset = (unsigned)((const char*)where - g_obj);
    if (offset < 0x400) sprintf(g_log + strlen(g_log), "%s%x ", what, offset); else sprintf(g_log + strlen(g_log), "%s- ", what);
}
// The stand-in of a constructor whose base classes noted themselves for the same place: their notes are taken out again.
static void Instead(const char* what, const void* where)
{
    static const char* const base[] = { "CBankFile::CBankFile", "CBaseClassNonCopyable::CBaseClassNonCopyable" }; char s[128];
    for (int i = 0; i < 2; ++i) { sprintf(s, "%s%x ", base[i], (unsigned)((const char*)where - g_obj)); size_t n = strlen(s), m = strlen(g_log); if (m >= n && strcmp(g_log + m - n, s) == 0) g_log[m - n] = 0; }
    Log(what, where);
}
static void Whole(const char* what, const void* where) { Log(what, where); if (!g_quiet) { g_quiet = true; g_whole = where; } }   // a destructor with base classes: they stay quiet up to the last one
template<class T> static T& At(void* p, int offset) { return *(T*)((char*)p + offset); }
void __cdecl operator delete(void* p) { if (!g_quiet) strcat(g_log, "delete "); if (p != g_obj) free(p); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char* Memory(int fill) { static double block[0x400 / 8]; memset(block, fill, sizeof block); g_obj = (char*)block; g_log[0] = 0; g_quiet = false; return g_obj; }
class Any { };
static void __fastcall Release(void* data) { CHECK(data == g_blob); strcat(g_log, "Release "); }
static void* Info(long references) { void** p = (void**)malloc(12); p[0] = (void*)references; p[1] = (void*)Release; p[2] = g_blob; return p; }   // the count block of a counted pointer
// Calls one function of a class table with zeros for its arguments (the first one a place for a result).
static void CallSlot(void* object, int slot, int words)
{
    union { void* at; void (Any::*f0)(); void (Any::*f1)(void*); void (Any::*f2)(void*, int); void (Any::*f3)(void*, int, int); void (Any::*f4)(void*, int, int, int); void (Any::*f5)(void*, int, int, int, int); void (Any::*f6)(void*, int, int, int, int, int); void (Any::*f7)(void*, int, int, int, int, int, int); } u;
    u.at = (*(void***)object)[slot]; Any* any = (Any*)object; g_last = "";
    switch (words) {
    case 0: (any->*u.f0)(); break;
    case 1: (any->*u.f1)(g_blob); break;
    case 2: (any->*u.f2)(g_blob, 0); break;
    case 3: (any->*u.f3)(g_blob, 0, 0); break;
    case 4: (any->*u.f4)(g_blob, 0, 0, 0); break;
    case 5: (any->*u.f5)(g_blob, 0, 0, 0, 0); break;
    case 6: (any->*u.f6)(g_blob, 0, 0, 0, 0, 0); break;
    case 7: (any->*u.f7)(g_blob, 0, 0, 0, 0, 0, 0); break;
    }
}
struct Slot { int index; int words; const char* function; };
static void CheckTable(void* object, const Slot* slots)
{
    for (; slots->function; ++slots) { CallSlot(object, slots->index, slots->words); if (strcmp(g_last, slots->function)) { ++g_fails; printf("slot %d: %s, expected %s\n", slots->index, g_last, slots->function); } }
    g_log[0] = 0;
}
static size_t g_base;                                                              // where the notes of the bases of an action begin: they are taken out again
static const void* g_action;
static char g_parent[0x400], g_guard[3][0x400], g_beam[3][0x400], g_look[16], g_emitter[3][16], g_boss[16]; static int g_helpers; static int g_pairs[4][4]; static int g_nPairs;
static float g_left[3], g_right[3], g_pos[3][3];
static void Component(char* thing, int type, void* component)                    // CThing::UsingComponents and Components: one component
{
    memset(thing + 0x20, 0, 0x24); *(unsigned long*)(thing + 0x20 + 4 * (type >> 5)) = 1UL << (type & 31); int* pair = g_pairs[g_nPairs++ & 3]; pair[0] = type; pair[1] = (int)component; At<void*>(thing, 0x44) = pair; At<void*>(thing, 0x48) = pair + 2;
}
static const char* Who(const void* p) { static char s[8]; for (int i = 0; i < 3; ++i) { if (p == g_guard[i]) { sprintf(s, "guard%d", i); return s; } if (p == g_beam[i]) { sprintf(s, "beam%d", i); return s; } } return p == g_parent ? "parent" : "??"; }
typedef std::pair<unsigned long, C3DVector> Place; typedef NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long> Parameters;
// Stand-ins.
typedef std::pair<unsigned long, NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long> > Desc;
template<> void __fastcall std::sort<Desc*, Parameters::CParticleUpdateCCompareParamDesc<unsigned long> >(Desc* first, Desc* last, Parameters::CParticleUpdateCCompareParamDesc<unsigned long>) { CHECK(first == last); }
template<> void __fastcall std::sort<Place*, Parameters::CParticleUpdateCCompareVector<unsigned long> >(Place* first, Place* last, Parameters::CParticleUpdateCCompareVector<unsigned long> less) { if (last - first == 2 && less(first[1], first[0])) { char t[16]; memcpy(t, first, 16); memcpy(first, first + 1, 16); memcpy(first + 1, t, 16); } }
CBaseClass::CBaseClass() { }
CBaseIntelligentPointer::CBaseIntelligentPointer() { Log("CBaseIntelligentPointer::CBaseIntelligentPointer", this); }
CBaseObject::CBaseObject(CBaseObject const &) { Log("CBaseObject::CBaseObject", this); }
CCharString::CCharString(const CCharString&) { *(void**)this = 0; }
CCharString::CCharString(const char* text, long length) { CHECK(length == -1); *(int*)this = strcmp(text, "weapon_pos_left_hand") == 0 ? 1 : strcmp(text, "weapon_pos_right_hand") == 0 ? 2 : 3; if (*(int*)this == 3) { strcat(g_log, text); strcat(g_log, " "); } }
CCombatActionBase::CCombatActionBase(CThingCreatureBase& creature, long priority, const CSoundPair& sound) : CCreatureActionBase(*(const CCreatureActionBase*)g_blob) { g_log[g_base] = 0; g_action = this; CHECK((char*)&creature == g_parent && priority == 150 && ((const long*)&sound)[0] == 11 && ((const long*)&sound)[1] == 22); strcat(g_log, "action+ "); }
template<> Parameters::~CParticleUpdateParameters() { }
CBaseClass::~CBaseClass() { }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Log("CBaseIntelligentPointer::~CBaseIntelligentPointer", this); }
CBaseObject::~CBaseObject() { g_quiet = false; }
CCharString::~CCharString() { if (*(int*)this == 3) strcat(g_log, "text- "); }
CCombatActionBase::~CCombatActionBase() { CHECK(this == g_action); strcat(g_log, "action- "); g_quiet = true; }
CCreatureActionBase::~CCreatureActionBase() { Log("CCreatureActionBase::~CCreatureActionBase", this); }
bool CCombatActionBase::AllowsCombinationAnims() const { Log("CCombatActionBase::AllowsCombinationAnims", this); return false; }
bool CCreatureActionBase::AllowsCombinationAnims() const { Log("CCreatureActionBase::AllowsCombinationAnims", this); return false; }
unsigned long __fastcall CCRC::Calc(unsigned long start, const void* data, unsigned long size) { CHECK(start == 0); return size == 15 && memcmp(data, "LIGHTNING_START", 15) == 0 ? 20 : size == 13 && memcmp(data, "LIGHTNING_END", 13) == 0 ? 10 : 0; }
bool CCreatureActionBase::CanAnimationTransitionOut() const { Log("CCreatureActionBase::CanAnimationTransitionOut", this); return false; }
CCreatureActionBase * CCombatActionBase::Clone() const { Log("CCombatActionBase::Clone", this); return 0; }
CCreatureActionBase * CCombatAction_Guildmaster_SpeedUpFollowersRelease::Clone() const { Log("CCombatAction_Guildmaster_SpeedUpFollowersRelease::Clone", this); return 0; }
long CTCBoss::CountLivingHelpers() { CHECK((char*)this == g_boss); return g_helpers; }
void CCreatureActionBase::EditUpdate(float) { Log("CCreatureActionBase::EditUpdate", this); }
void CCombatActionBase::FinishAction() { Log("CCombatActionBase::FinishAction", this); }
void CCombatAction_Guildmaster_SpeedUpFollowersRelease::FinishAction() { Log("CCombatAction_Guildmaster_SpeedUpFollowersRelease::FinishAction", this); }
void CCreatureActionBase::FinishAction() { Log("CCreatureActionBase::FinishAction", this); }
void CCombatActionBase::FrameUpdate() { Log("CCombatActionBase::FrameUpdate", this); }
void CCreatureActionBase::FrameUpdate() { Log("CCreatureActionBase::FrameUpdate", this); }
void CTCCreatureModeManager::CModeBase::FrameUpdate() { Log("base", this); }
C3DVector CCombatActionBase::GetActionMovementVector() const { Log("CCombatActionBase::GetActionMovementVector", this); return *(const C3DVector*)g_blob; }
float CCreatureActionBase::GetActionSpeedParameter() const { Log("CCreatureActionBase::GetActionSpeedParameter", this); return 0.0f; }
float CCreatureActionBase::GetActionStartRunningTimeSeconds() const { Log("CCreatureActionBase::GetActionStartRunningTimeSeconds", this); return 0.0f; }
long CCombatActionBase::GetAnimDelayTime() const { Log("CCombatActionBase::GetAnimDelayTime", this); return 0; }
long CCreatureActionBase::GetAnimDelayTime() const { Log("CCreatureActionBase::GetAnimDelayTime", this); return 0; }
unsigned long CCombatActionBase::GetAnimExtraFlags() const { Log("CCombatActionBase::GetAnimExtraFlags", this); return 0; }
unsigned long CCreatureActionBase::GetAnimExtraFlags() const { Log("CCreatureActionBase::GetAnimExtraFlags", this); return 0; }
long CCombatActionBase::GetAnimationIndex() const { Log("CCombatActionBase::GetAnimationIndex", this); return 0; }
long CCreatureActionBase::GetAnimationIndex() const { Log("CCreatureActionBase::GetAnimationIndex", this); return 0; }
long CCombatActionBase::GetAnimationTransitionInTime() const { Log("CCombatActionBase::GetAnimationTransitionInTime", this); return 0; }
long CCreatureActionBase::GetAnimationTransitionInTime() const { Log("CCreatureActionBase::GetAnimationTransitionInTime", this); return 0; }
long CCreatureActionBase::GetAnimationTransitionOutTime() const { Log("CCreatureActionBase::GetAnimationTransitionOutTime", this); return 0; }
float CCombatActionBase::GetDamageMultiplier() const { Log("CCombatActionBase::GetDamageMultiplier", this); return 0.0f; }
float CCombatActionBase::GetFrameUpdateTime() const { Log("CCombatActionBase::GetFrameUpdateTime", this); return 0.0f; }
float CCreatureActionBase::GetFrameUpdateTime() const { Log("CCreatureActionBase::GetFrameUpdateTime", this); return 0.0f; }
bool NGraphicAppearance::CTCGraphicAppearance::GetHelperPoint(const CCharString& name, long index, unsigned long flags, C3DVector& point, float blend) const { CHECK((char*)this == g_look && index == 0 && flags == 0 && blend == 1.0f); memcpy(&point, *(char**)&name == (char*)1 ? g_left : g_right, 12); return true; }
float CCombatActionBase::GetIsToFaceTargetCone() const { Log("CCombatActionBase::GetIsToFaceTargetCone", this); return 0.0f; }
float CCombatActionBase::GetIsToFaceTargetMinDist() const { Log("CCombatActionBase::GetIsToFaceTargetMinDist", this); return 0.0f; }
C3DVector CCombatActionBase::GetNextPos() const { Log("CCombatActionBase::GetNextPos", this); return *(const C3DVector*)g_blob; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return (CBaseObject*)PData; }                      // the thing itself stands in for its counted pointer
const C3DVector& CThing::GetPos() const { for (int i = 0; i < 3; ++i) if ((char*)this == g_guard[i]) return *(const C3DVector*)g_pos[i]; CHECK(false); return *(const C3DVector*)g_pos[0]; }
CSoundPair __fastcall CCombatActionBase::GetSoundPair(const CThingCreatureBase& creature, const CCharString&) { CHECK((char*)&creature == g_parent); strcat(g_log, "sound "); g_base = strlen(g_log); CSoundPair pair; ((long*)&pair)[0] = 11; ((long*)&pair)[1] = 22; return pair; }
CCharString CCombatActionBase::GetStrikeEventHelperName() const { Log("CCombatActionBase::GetStrikeEventHelperName", this); return *(const CCharString*)g_blob; }
CCharString CCreatureActionBase::GetStrikeEventHelperName() const { Log("CCreatureActionBase::GetStrikeEventHelperName", this); return *(const CCharString*)g_blob; }
float CCombatActionBase::GetTotalTimeSeconds() const { Log("CCombatActionBase::GetTotalTimeSeconds", this); return 0.0f; }
float CCreatureActionBase::GetTotalTimeSeconds() const { Log("CCreatureActionBase::GetTotalTimeSeconds", this); return 0.0f; }
CTCWeaponTrail * CCombatActionBase::GetWeaponTrailUsedInStrikeAction(long &) const { Log("CCombatActionBase::GetWeaponTrailUsedInStrikeAction", this); return 0; }
CTCWeaponTrail * CCreatureActionBase::GetWeaponTrailUsedInStrikeAction(long &) const { Log("CCreatureActionBase::GetWeaponTrailUsedInStrikeAction", this); return 0; }
void CCombatActionBase::Initialise() { Log("CCombatActionBase::Initialise", this); }
void CCombatAction_Guildmaster_SpeedUpFollowersRelease::Initialise() { Log("CCombatAction_Guildmaster_SpeedUpFollowersRelease::Initialise", this); }
void CCreatureActionBase::Initialise() { Log("CCreatureActionBase::Initialise", this); }
void CCombatActionBase::InitialiseActionMovement() { Log("CCombatActionBase::InitialiseActionMovement", this); }
void CCreatureActionBase::InitialiseActionMovement() { Log("CCreatureActionBase::InitialiseActionMovement", this); }
bool CCreatureActionBase::IsAbleToBeAttacked() const { Log("CCreatureActionBase::IsAbleToBeAttacked", this); return false; }
bool CCombatActionBase::IsActionReadyForInterruption() const { Log("CCombatActionBase::IsActionReadyForInterruption", this); return false; }
bool CCreatureActionBase::IsActionReadyForInterruption() const { Log("CCreatureActionBase::IsActionReadyForInterruption", this); return false; }
bool CCombatActionBase::IsActionReadyForInterruptionByMovement(C3DVector const &) const { Log("CCombatActionBase::IsActionReadyForInterruptionByMovement", this); return false; }
bool CCreatureActionBase::IsActionReadyForInterruptionByMovement(C3DVector const &) const { Log("CCreatureActionBase::IsActionReadyForInterruptionByMovement", this); return false; }
bool CCombatActionBase::IsActionWithStrikeEventHelperName() const { Log("CCombatActionBase::IsActionWithStrikeEventHelperName", this); return false; }
bool CCreatureActionBase::IsActionWithStrikeEventHelperName() const { Log("CCreatureActionBase::IsActionWithStrikeEventHelperName", this); return false; }
bool CCreatureActionBase::IsAffectedByHaste() const { Log("CCreatureActionBase::IsAffectedByHaste", this); return false; }
bool CCreatureActionBase::IsAffectedByHeroStats() const { Log("CCreatureActionBase::IsAffectedByHeroStats", this); return false; }
bool CCreatureActionBase::IsAllowingAnimationMovementToMoveSpeakAndWaitCameras() const { Log("CCreatureActionBase::IsAllowingAnimationMovementToMoveSpeakAndWaitCameras", this); return false; }
bool CCreatureActionBase::IsAlwaysPhysicsPushableBySelfAvoidance() const { Log("CCreatureActionBase::IsAlwaysPhysicsPushableBySelfAvoidance", this); return false; }
bool CCreatureActionBase::IsAlwaysUseAnimationMovement() const { Log("CCreatureActionBase::IsAlwaysUseAnimationMovement", this); return false; }
bool CCombatActionBase::IsBlockCounter() const { Log("CCombatActionBase::IsBlockCounter", this); return false; }
bool CCreatureActionBase::IsBlockCounter() const { Log("CCreatureActionBase::IsBlockCounter", this); return false; }
bool CCombatActionBase::IsBlockable() const { Log("CCombatActionBase::IsBlockable", this); return false; }
bool CCreatureActionBase::IsBlockable() const { Log("CCreatureActionBase::IsBlockable", this); return false; }
bool CCreatureActionBase::IsClearingMovementVector() const { Log("CCreatureActionBase::IsClearingMovementVector", this); return false; }
bool CCombatActionBase::IsDecapitatingAttack() const { Log("CCombatActionBase::IsDecapitatingAttack", this); return false; }
bool CCreatureActionBase::IsDecapitatingAttack() const { Log("CCreatureActionBase::IsDecapitatingAttack", this); return false; }
bool CCombatActionBase::IsKnockdownStrike() const { Log("CCombatActionBase::IsKnockdownStrike", this); return false; }
bool CCreatureActionBase::IsKnockdownStrike() const { Log("CCreatureActionBase::IsKnockdownStrike", this); return false; }
bool CCombatActionBase::IsMeleeFlourish() const { Log("CCombatActionBase::IsMeleeFlourish", this); return false; }
bool CCreatureActionBase::IsMeleeFlourish() const { Log("CCreatureActionBase::IsMeleeFlourish", this); return false; }
bool CCombatActionBase::IsMovementUsingPhysics() const { Log("CCombatActionBase::IsMovementUsingPhysics", this); return false; }
bool CCreatureActionBase::IsMovementUsingPhysics() const { Log("CCreatureActionBase::IsMovementUsingPhysics", this); return false; }
bool CCreatureActionBase::IsOverrideableByActionOfSamePriority() const { Log("CCreatureActionBase::IsOverrideableByActionOfSamePriority", this); return false; }
bool CCreatureActionBase::IsPartOfComboChain() const { Log("CCreatureActionBase::IsPartOfComboChain", this); return false; }
bool CCreatureActionBase::IsPhysicsPushableByHero() const { Log("CCreatureActionBase::IsPhysicsPushableByHero", this); return false; }
bool CCreatureActionBase::IsPlayHitResponse() const { Log("CCreatureActionBase::IsPlayHitResponse", this); return false; }
bool CCreatureActionBase::IsPlayingAnimation() const { Log("CCreatureActionBase::IsPlayingAnimation", this); return false; }
bool CCreatureActionBase::IsPreventingLookTurning() const { Log("CCreatureActionBase::IsPreventingLookTurning", this); return false; }
bool CCreatureActionBase::IsPreventingNormalMovement() const { Log("CCreatureActionBase::IsPreventingNormalMovement", this); return false; }
bool CCreatureActionBase::IsPreventingQuickAccessItemUsage() const { Log("CCreatureActionBase::IsPreventingQuickAccessItemUsage", this); return false; }
bool CCreatureActionBase::IsQueuable() const { Log("CCreatureActionBase::IsQueuable", this); return false; }
bool CCombatActionBase::IsStrikeAction() const { Log("CCombatActionBase::IsStrikeAction", this); return false; }
bool CCreatureActionBase::IsStrikeAction() const { Log("CCreatureActionBase::IsStrikeAction", this); return false; }
bool CCombatActionBase::IsStrikeEvent(long) const { Log("CCombatActionBase::IsStrikeEvent", this); return false; }
bool CCreatureActionBase::IsStrikeEvent(long) const { Log("CCreatureActionBase::IsStrikeEvent", this); return false; }
bool CCombatActionBase::IsStrikeEventActive() const { Log("CCombatActionBase::IsStrikeEventActive", this); return false; }
bool CCreatureActionBase::IsStrikeEventActive() const { Log("CCreatureActionBase::IsStrikeEventActive", this); return false; }
bool CCombatActionBase::IsStrikeEventFinishedBeingActive() const { Log("CCombatActionBase::IsStrikeEventFinishedBeingActive", this); return false; }
bool CCreatureActionBase::IsStrikeEventFinishedBeingActive() const { Log("CCreatureActionBase::IsStrikeEventFinishedBeingActive", this); return false; }
bool CCombatActionBase::IsToAlignWithGroundNormal() const { Log("CCombatActionBase::IsToAlignWithGroundNormal", this); return false; }
bool CCreatureActionBase::IsToCauseRecoil() const { Log("CCreatureActionBase::IsToCauseRecoil", this); return false; }
bool CCreatureActionBase::IsToEvadeAllHits() const { Log("CCreatureActionBase::IsToEvadeAllHits", this); return false; }
bool CCombatActionBase::IsToFaceTarget() const { Log("CCombatActionBase::IsToFaceTarget", this); return false; }
bool CCombatActionBase::IsToFaceTargetAtStart() const { Log("CCombatActionBase::IsToFaceTargetAtStart", this); return false; }
bool CCreatureActionBase::IsToHaveEmptyHands() const { Log("CCreatureActionBase::IsToHaveEmptyHands", this); return false; }
bool CCombatActionBase::IsToHitProneThings() const { Log("CCombatActionBase::IsToHitProneThings", this); return false; }
bool CCombatActionBase::IsToPerformActionOnStrike() const { Log("CCombatActionBase::IsToPerformActionOnStrike", this); return false; }
bool CCreatureActionBase::IsToReplaceItemIfRemoved() const { Log("CCreatureActionBase::IsToReplaceItemIfRemoved", this); return false; }
bool CCombatActionBase::IsToUseRotationInAnimation() const { Log("CCombatActionBase::IsToUseRotationInAnimation", this); return false; }
bool CCombatActionBase::IsUsingAnimationMovement() const { Log("CCombatActionBase::IsUsingAnimationMovement", this); return false; }
bool CCreatureActionBase::IsUsingAnimationMovement() const { Log("CCreatureActionBase::IsUsingAnimationMovement", this); return false; }
bool CCreatureActionBase::IsUsingForcedMovement() const { Log("CCreatureActionBase::IsUsingForcedMovement", this); return false; }
bool CCombatActionBase::IsVitalStrike() const { Log("CCombatActionBase::IsVitalStrike", this); return false; }
bool CCreatureActionBase::IsVitalStrike() const { Log("CCreatureActionBase::IsVitalStrike", this); return false; }
void CThing::Kill(bool now) { CHECK(now); sprintf(g_log + strlen(g_log), "kill:%s ", Who(this)); }
void CCombatActionBase::OnAnimationLoaded() { Log("CCombatActionBase::OnAnimationLoaded", this); }
void CCreatureActionBase::OnAnimationLoaded() { Log("CCreatureActionBase::OnAnimationLoaded", this); }
void CCombatActionBase::OnBlowBlocked(bool) { Log("CCombatActionBase::OnBlowBlocked", this); }
void CCreatureActionBase::OnBlowBlocked(bool) { Log("CCreatureActionBase::OnBlowBlocked", this); }
void CCreatureActionBase::OnFollowUpActionFailedToAdd() { Log("CCreatureActionBase::OnFollowUpActionFailedToAdd", this); }
void CCreatureActionBase::OnFrameUpdate(float) { Log("CCreatureActionBase::OnFrameUpdate", this); }
bool CCreatureActionBase::OverrideFaceWithDefault() const { Log("CCreatureActionBase::OverrideFaceWithDefault", this); return false; }
void CCombatActionBase::PerformAction() { Log("CCombatActionBase::PerformAction", this); }
bool CCreatureActionBase::PreventSneaking() const { Log("CCreatureActionBase::PreventSneaking", this); return false; }
bool CThingCreatureBase::SetCurrentAction(const CCreatureActionBase& action) { CHECK((char*)this == g_parent && (const void*)&action == g_action); strcat(g_log, "start "); return true; }
void CTCDParticleEmitter::SetEmitterUpdateParameters(const Parameters& parameters)
{
    int i = 0; while (i < 2 && (char*)this != g_emitter[i]) ++i; CHECK((char*)this == g_emitter[i]); sprintf(g_log + strlen(g_log), "aim%d ", i);
    const Place* place = *(const Place* const*)((const char*)&parameters + 4); CHECK(*(const Place* const*)((const char*)&parameters + 8) - place == 2); const float* end = (const float*)&place[0]; const float* start = (const float*)&place[1];     // sorted by the number of the name
    CHECK(((const int*)end)[0] == 10 && ((const int*)start)[0] == 20); for (int k = 0; k < 3; ++k) CHECK(start[k + 1] == (g_left[k] + g_right[k]) * 0.5f && end[k + 1] == g_pos[i][k] + (k == 2 ? 1.75f : 0.0f));
}
void CCreatureActionBase::SetHitDirection(C3DVector) { Log("CCreatureActionBase::SetHitDirection", this); }
void CCreatureActionBase::SetHitPosition(C3DVector) { Log("CCreatureActionBase::SetHitPosition", this); }
void CCreatureActionBase::SetHitter(CThing const &) { Log("CCreatureActionBase::SetHitter", this); }
void CCombatActionBase::UpdateActionMoveToPos() { Log("CCombatActionBase::UpdateActionMoveToPos", this); }
void CCreatureActionBase::UpdateActionMoveToPos() { Log("CCreatureActionBase::UpdateActionMoveToPos", this); }
void CCombatActionBase::UpdateActionRunningTime() { Log("CCombatActionBase::UpdateActionRunningTime", this); }
void CCreatureActionBase::UpdateActionRunningTime() { Log("CCreatureActionBase::UpdateActionRunningTime", this); }
void CBaseObject::Validate() const { Log("CBaseObject::Validate", this); }
bool CCreatureActionBase::WaitForMeshToLoad() const { Log("CCreatureActionBase::WaitForMeshToLoad", this); return false; }

static const Slot g_slots[] = {                       // class table 0x01286C4C of Fable.exe
    { 1, 0, "CBaseObject::Validate" },
    { 2, 1, "CCreatureActionBase::EditUpdate" },
    { 3, 0, "CCombatActionBase::PerformAction" },
    { 4, 0, "CCombatAction_Guildmaster_SpeedUpFollowersRelease::FinishAction" },
    { 5, 0, "CCreatureActionBase::IsPlayingAnimation" },
    { 6, 0, "CCombatActionBase::GetAnimDelayTime" },
    { 7, 0, "CCombatActionBase::GetAnimationIndex" },
    { 8, 0, "CCombatActionBase::GetAnimationTransitionInTime" },
    { 9, 0, "CCreatureActionBase::GetAnimationTransitionOutTime" },
    { 10, 0, "CCombatActionBase::GetAnimExtraFlags" },
    { 11, 0, "CCombatAction_Guildmaster_SpeedUpFollowersRelease::Clone" },
    { 12, 0, "CCombatAction_Guildmaster_SpeedUpFollowersRelease::Initialise" },
    { 13, 1, "CCombatActionBase::IsStrikeEvent" },
    { 14, 0, "CCombatActionBase::IsStrikeEventActive" },
    { 15, 0, "CCombatActionBase::IsStrikeAction" },
    { 16, 0, "CCreatureActionBase::IsPartOfComboChain" },
    { 17, 0, "CCombatActionBase::IsStrikeEventFinishedBeingActive" },
    { 18, 0, "CCombatActionBase::IsVitalStrike" },
    { 19, 0, "CCombatActionBase::IsKnockdownStrike" },
    { 20, 0, "CCombatActionBase::IsBlockCounter" },
    { 21, 0, "CCombatActionBase::IsMeleeFlourish" },
    { 22, 0, "CCombatActionBase::IsActionWithStrikeEventHelperName" },
    { 24, 0, "CCreatureActionBase::IsOverrideableByActionOfSamePriority" },
    { 25, 1, "CCreatureActionBase::OnFrameUpdate" },
    { 26, 0, "CCreatureActionBase::IsQueuable" },
    { 27, 0, "CCombatActionBase::IsActionReadyForInterruption" },
    { 28, 1, "CCombatActionBase::IsActionReadyForInterruptionByMovement" },
    { 29, 0, "CCombatActionBase::IsBlockable" },
    { 30, 0, "CCreatureActionBase::IsAffectedByHaste" },
    { 31, 0, "CCreatureActionBase::IsAffectedByHeroStats" },
    { 32, 0, "CCreatureActionBase::IsPhysicsPushableByHero" },
    { 33, 0, "CCreatureActionBase::IsAlwaysPhysicsPushableBySelfAvoidance" },
    { 34, 0, "CCreatureActionBase::IsAlwaysUseAnimationMovement" },
    { 35, 0, "CCreatureActionBase::IsClearingMovementVector" },
    { 36, 0, "CCreatureActionBase::IsToHaveEmptyHands" },
    { 37, 0, "CCreatureActionBase::IsToReplaceItemIfRemoved" },
    { 38, 0, "CCreatureActionBase::IsAllowingAnimationMovementToMoveSpeakAndWaitCameras" },
    { 39, 0, "CCreatureActionBase::IsPreventingQuickAccessItemUsage" },
    { 40, 1, "CCreatureActionBase::SetHitter" },
    { 41, 1, "CCreatureActionBase::SetHitDirection" },
    { 42, 1, "CCreatureActionBase::SetHitPosition" },
    { 43, 1, "CCombatActionBase::GetWeaponTrailUsedInStrikeAction" },
    { 44, 0, "CCombatActionBase::GetTotalTimeSeconds" },
    { 45, 0, "CCreatureActionBase::IsToEvadeAllHits" },
    { 46, 0, "CCreatureActionBase::IsToCauseRecoil" },
    { 47, 0, "CCreatureActionBase::IsAbleToBeAttacked" },
    { 48, 0, "CCreatureActionBase::IsPlayHitResponse" },
    { 49, 0, "CCreatureActionBase::IsPreventingNormalMovement" },
    { 50, 0, "CCreatureActionBase::IsPreventingLookTurning" },
    { 51, 1, "CCombatActionBase::OnBlowBlocked" },
    { 52, 0, "CCreatureActionBase::OnFollowUpActionFailedToAdd" },
    { 53, 0, "CCombatActionBase::UpdateActionRunningTime" },
    { 54, 0, "CCombatActionBase::IsDecapitatingAttack" },
    { 55, 0, "CCreatureActionBase::PreventSneaking" },
    { 56, 0, "CCombatActionBase::FrameUpdate" },
    { 57, 0, "CCombatActionBase::IsUsingAnimationMovement" },
    { 58, 0, "CCreatureActionBase::IsUsingForcedMovement" },
    { 59, 0, "CCombatActionBase::IsMovementUsingPhysics" },
    { 60, 0, "CCombatActionBase::UpdateActionMoveToPos" },
    { 61, 0, "CCombatActionBase::InitialiseActionMovement" },
    { 62, 0, "CCombatActionBase::GetFrameUpdateTime" },
    { 63, 0, "CCreatureActionBase::GetActionSpeedParameter" },
    { 64, 0, "CCreatureActionBase::GetActionStartRunningTimeSeconds" },
    { 65, 0, "CCreatureActionBase::OverrideFaceWithDefault" },
    { 66, 0, "CCombatActionBase::AllowsCombinationAnims" },
    { 67, 0, "CCreatureActionBase::CanAnimationTransitionOut" },
    { 68, 0, "CCombatActionBase::OnAnimationLoaded" },
    { 69, 0, "CCreatureActionBase::WaitForMeshToLoad" },
    { 70, 1, "CCombatActionBase::GetNextPos" },
    { 71, 0, "CCombatActionBase::IsToUseRotationInAnimation" },
    { 72, 0, "CCombatActionBase::IsToAlignWithGroundNormal" },
    { 73, 0, "CCombatActionBase::IsToFaceTarget" },
    { 74, 0, "CCombatActionBase::IsToFaceTargetAtStart" },
    { 75, 1, "CCombatActionBase::GetActionMovementVector" },
    { 76, 0, "CCombatActionBase::IsToPerformActionOnStrike" },
    { 77, 0, "CCombatActionBase::IsToHitProneThings" },
    { 78, 0, "CCombatActionBase::GetIsToFaceTargetCone" },
    { 79, 0, "CCombatActionBase::GetIsToFaceTargetMinDist" },
    { 80, 0, "CCombatActionBase::GetDamageMultiplier" },
    { 0, 0, 0 } };
static void Test()
{
    char* memory = Memory(0xAB); if (g_fails > 1000) ((NCreatureMode::CModeGuildmasterPowerUpSpeed*)memory)->NCreatureMode::CModeGuildmasterPowerUpSpeed::FrameUpdate();      // never runs: the row's object has to be there, because the constructor stands in the class
    new (memory) CCombatAction_Guildmaster_SpeedUpFollowersRelease(*(CThingCreatureBase*)g_parent); EXPECT("SWORD_SWING sound action+ text- "); CHECK(sizeof(CCombatAction_Guildmaster_SpeedUpFollowersRelease) == 0x114 && At<unsigned>(memory, 0x114) == 0xABABABABu); CheckTable(memory, g_slots);
}

int main()
{
    Test();
    printf(g_fails ? "008e4940_TEST FAIL\n" : "008e4940_TEST PASS\n");
    return g_fails ? 1 : 0;
}
