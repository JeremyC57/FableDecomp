// Behaviour test for 0x0071A550: NTCScriptedControl::CActionTalkToThing's deleting destructor -- the destructor, then the memory when bit 0 of the flags is set
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_STLP_PASS22_FLARE_ABI
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_CLOSE
#define FABLE_RETAIL_CSUBTITLERENDERER
#define FABLE_RETAIL_CSUBTITLERENDERER_INCUTSCENE
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_CTOR_DTOR
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGCREATUREBASE_FINISHACTION
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CASUSPENDABLEPROCESS_ACTIVE_PASS27
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ISACTIONLISTEMPTY
#define FABLE_RETAIL_CTHING_PEEKTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CACTIONSUMMONERLIGHTNINGATTACKTARGET_PTARGET
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHING_VIRTUALS
#define FABLE_RETAIL_SCRIPTEDTHING_ACTION_OWNERS
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ISLOCKED
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_CLEANUPALLACTIONS
#define FABLE_RETAIL_CACTIONMOVETO_CONSTRUCTORS
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE_INLINE_CTOR
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CVECTORMAP_ORIGINAL_FIND
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHING
#define FABLE_RETAIL_SCRIPTEDTHING_FOLLOW_ROUTE
#define FABLE_RETAIL_SCRIPT_MOVE_ENUM
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ACTIONBASE
#define FABLE_RETAIL_CTCSCRIPTEDCONTROL_ADD_ACTION
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCREATUREACTION_UNSHEATHEWEAPONS
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29
#define FABLE_RETAIL_SUBTITLED_MESSAGE_PASS29
#define FABLE_RETAIL_SUBTITLE_GETMESSAGES_PASS30
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_ADDEVENT
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_ORIGINAL_PASS26
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptGameResourceObjectScriptedThing.h"
#include "engine/NTCScriptedControl_CActionMoveTo.h"
#include "engine/ThingAlive.h"
#include "engine/NTCScriptedControl_CActionTurnToFacePosition.h"
#include "engine/NTCScriptedControl_CActionPickUpGenericBox.h"
#include "engine/NTCScriptedControl_CActionStopScripting.h"
#include "engine/CTCCreatureModeManager.h"
#include "stlport/fable_containers.h"
#include "engine/EAIStateGroupType.h"
#include "engine/CThingAICreature.h"
#include "engine/CMainGameComponent.h"
#include "engine/CASuspendableProcess.h"
#include "engine/NTCScriptedControl_CActionPerformExpression.h"
#include "engine/NTCScriptedControl_CActionWaitForThingToFinishPerformingTasks.h"
#include "engine/NTCScriptedControl_CActionFireProjectileWeapon.h"
#include "engine/NTCScriptedControl_CActionWait.h"
#include "engine/NTCScriptedControl_CActionPlayAnimation.h"
#include "engine/NTCScriptedControl_CActionPlayCombatAnimation.h"
#include "engine/NTCScriptedControl_CActionDropGenericBox.h"
#include "engine/NTCScriptedControl_CActionSummonerLightningAttackTarget.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/CCombatActionBase.h"
#include "engine/EUnsheatheWeaponType.h"
#include "engine/CCreatureAction_UnsheatheWeapons.h"
#include "engine/NTCScriptedControl_CActionDoCreatureAction.h"
#include "engine/NTCScriptedControl_CActionTalkToThing.h"
#include "engine/CExpressionDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCEntityEvents.h"
#include "engine/NEntityEvents_CEventExpressionPerformedTo.h"
#include "engine/CPlayerGui.h"
#include "engine/CDateAndTime.h"
#ifndef FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR
#endif
#include "engine/C3DVector.h"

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
extern "C" void __cdecl RowFunction();                                         // the row's function: the linker takes this name for its real one
#pragma comment(linker, "/alternatename:_RowFunction=??_GCActionTalkToThing@NTCScriptedControl@@UAEPAXI@Z")
typedef void* (Any::*Deleting)(unsigned int);
static Deleting Function() { union { void* at; Deleting call; } u; u.at = (void*)RowFunction; return u.call; }
// Stand-ins.
NTCScriptedControl::CActionTalkBase::CActionTalkBase(CThing &, bool, bool, bool) { Log("NTCScriptedControl::CActionTalkBase::CActionTalkBase", this); }
CBaseClass::CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { Log("CBaseClassNonCopyable::CBaseClassNonCopyable", this); }
CCharString::CCharString(const CCharString&) { *(void**)this = 0; }
CCharString::CCharString() : PStringData(0) { Log("CCharString::CCharString", this); }
CScriptThing::CScriptThing(CScriptThing const &) { Log("CScriptThing::CScriptThing", this); }
CScriptThing::CScriptThing() { Log("CScriptThing::CScriptThing", this); }
CSubtitledMessage::CSubtitledMessage(CSubtitledMessage const &) { Log("CSubtitledMessage::CSubtitledMessage", this); }
CSubtitledMessage::CSubtitledMessage() { Log("CSubtitledMessage::CSubtitledMessage", this); }
CWideString::CWideString() : PStringData(0) { Log("CWideString::CWideString", this); }
CTCScriptedControl::CActionBase::~CActionBase() { Log("action-", this); g_quiet = true; }                    // its base class stays quiet
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { g_quiet = false; }
CCharString::~CCharString() { Log("string-", this); }
CSubtitledMessage::~CSubtitledMessage() { Log("CSubtitledMessage::~CSubtitledMessage", this); }
CWideString::~CWideString() { Log("CWideString::~CWideString", this); }
CCharString const & CCharString::operator=(CCharString const &) { Log("CCharString::operator=", this); return *(CCharString const*)g_blob; }
CWideString const & CWideString::operator=(CWideString const &) { Log("CWideString::operator=", this); return *(CWideString const*)g_blob; }
void CScriptThing::DecrementScriptCounter() { Log("CScriptThing::DecrementScriptCounter", this); }
void NTCScriptedControl::CActionTalkToThing::DisplayText() { Log("NTCScriptedControl::CActionTalkToThing::DisplayText", this); }
CCharString NTCScriptedControl::CActionTalkToThing::GetActionName() const { Log("NTCScriptedControl::CActionTalkToThing::GetActionName", this); return *(const CCharString*)g_blob; }
bool CScriptThing::GetActivationTriggerStatus() const { Log("CScriptThing::GetActivationTriggerStatus", this); return false; }
float CScriptThing::GetAngleXY() const { Log("CScriptThing::GetAngleXY", this); return 0.0f; }
CCharString CScriptThing::GetCurrentMapName() const { Log("CScriptThing::GetCurrentMapName", this); return *(const CCharString*)g_blob; }
EScriptAIPriority CScriptThing::GetCurrentScriptPriority() const { Log("CScriptThing::GetCurrentScriptPriority", this); return (EScriptAIPriority)0; }
EAIStateGroupType CScriptThing::GetCurrentStateGroupType() const { Log("CScriptThing::GetCurrentStateGroupType", this); return (EAIStateGroupType)0; }
CCharString CScriptThing::GetDataString() const { Log("CScriptThing::GetDataString", this); return *(const CCharString*)g_blob; }
CCharString CScriptThing::GetDefName() const { Log("CScriptThing::GetDefName", this); return *(const CCharString*)g_blob; }
C3DVector CScriptThing::GetFocalPos() const { Log("CScriptThing::GetFocalPos", this); return *(const C3DVector*)g_blob; }
CCharString CScriptThing::GetHomeMapName() const { Log("CScriptThing::GetHomeMapName", this); return *(const CCharString*)g_blob; }
C3DVector CScriptThing::GetHomePos() const { Log("CScriptThing::GetHomePos", this); return *(const C3DVector*)g_blob; }
CCharString const & CScriptThing::GetName() const { Log("CScriptThing::GetName", this); return *(CCharString const*)g_blob; }
CThing * CScriptThing::GetPThing() const { Log("CScriptThing::GetPThing", this); return 0; }
unsigned __int64 CScriptThing::GetPThingUniqueID() const { Log("CScriptThing::GetPThingUniqueID", this); return 0; }
C3DVector const & CScriptThing::GetPos() const { Log("CScriptThing::GetPos", this); return *(C3DVector const*)g_blob; }
long CScriptThing::GetScriptCounter() { Log("CScriptThing::GetScriptCounter", this); return 0; }
void CScriptThing::IncrementScriptCounter() { Log("CScriptThing::IncrementScriptCounter", this); }
bool CScriptThing::IsAlive() const { Log("CScriptThing::IsAlive", this); return false; }
bool CScriptThing::IsAwareOfHero() const { Log("CScriptThing::IsAwareOfHero", this); return false; }
bool CScriptThing::IsBeingCarriedBy(CCharString const &) const { Log("CScriptThing::IsBeingCarriedBy", this); return false; }
bool CScriptThing::IsDead() const { Log("CScriptThing::IsDead", this); return false; }
bool CScriptThing::IsEqualTo(CScriptThing const &) const { Log("CScriptThing::IsEqualTo", this); return false; }
bool CScriptThing::IsNull() const { Log("CScriptThing::IsNull", this); return false; }
bool CScriptThing::IsOpenDoor() const { Log("CScriptThing::IsOpenDoor", this); return false; }
bool CScriptThing::IsSneaking() const { Log("CScriptThing::IsSneaking", this); return false; }
bool CScriptThing::IsSummonedCreature() const { Log("CScriptThing::IsSummonedCreature", this); return false; }
bool CScriptThing::IsUnconscious() const { Log("CScriptThing::IsUnconscious", this); return false; }
bool CScriptThing::IsUsable() const { Log("CScriptThing::IsUsable", this); return false; }
bool CScriptThing::MsgAttackedWithBareHandsWithoutHittingAnything() const { Log("CScriptThing::MsgAttackedWithBareHandsWithoutHittingAnything", this); return false; }
bool CScriptThing::MsgAttackedWithMeleeWeaponWithoutHittingAnything() const { Log("CScriptThing::MsgAttackedWithMeleeWeaponWithoutHittingAnything", this); return false; }
bool CScriptThing::MsgExpressionPerformedTo(CCharString &) const { Log("CScriptThing::MsgExpressionPerformedTo", this); return false; }
bool CScriptThing::MsgGetThingsKilled(std::vector<unsigned long, std::allocator<unsigned long> > &) const { Log("CScriptThing::MsgGetThingsKilled", this); return false; }
bool CScriptThing::MsgHitEnemyWithBareHands() const { Log("CScriptThing::MsgHitEnemyWithBareHands", this); return false; }
bool CScriptThing::MsgHitEnemyWithMeleeWeapon() const { Log("CScriptThing::MsgHitEnemyWithMeleeWeapon", this); return false; }
bool CScriptThing::MsgHitEnemyWithRangedWeapon() const { Log("CScriptThing::MsgHitEnemyWithRangedWeapon", this); return false; }
bool CScriptThing::MsgHitFriendWithBareHands() const { Log("CScriptThing::MsgHitFriendWithBareHands", this); return false; }
bool CScriptThing::MsgHitFriendWithMeleeWeapon() const { Log("CScriptThing::MsgHitFriendWithMeleeWeapon", this); return false; }
bool CScriptThing::MsgHitFriendWithRangedWeapon() const { Log("CScriptThing::MsgHitFriendWithRangedWeapon", this); return false; }
long CScriptThing::MsgHowLongWasExpressionPerformed() const { Log("CScriptThing::MsgHowLongWasExpressionPerformed", this); return 0; }
bool CScriptThing::MsgIsHitBy(CCharString const &) const { Log("CScriptThing::MsgIsHitBy", this); return false; }
bool CScriptThing::MsgIsHitByAnyAggressiveSpecialAbilityFrom(CCharString const &) const { Log("CScriptThing::MsgIsHitByAnyAggressiveSpecialAbilityFrom", this); return false; }
bool CScriptThing::MsgIsHitByAnyNonAggressiveSpecialAbilityFrom(CCharString const &) const { Log("CScriptThing::MsgIsHitByAnyNonAggressiveSpecialAbilityFrom", this); return false; }
bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(CCharString const &) const { Log("CScriptThing::MsgIsHitByAnySpecialAbilityFrom", this); return false; }
bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility, CCharString const &) const { Log("CScriptThing::MsgIsHitBySpecialAbilityFrom", this); return false; }
bool CScriptThing::MsgIsHitByWithDecapitate(CCharString const &) const { Log("CScriptThing::MsgIsHitByWithDecapitate", this); return false; }
bool CScriptThing::MsgIsHitByWithFlourish(CCharString const &) const { Log("CScriptThing::MsgIsHitByWithFlourish", this); return false; }
bool CScriptThing::MsgIsHitByWithProjectileWeapon(CCharString const &, float &) const { Log("CScriptThing::MsgIsHitByWithProjectileWeapon", this); return false; }
bool CScriptThing::MsgIsHitByWithWeapon(CCharString const &, CCharString const &) const { Log("CScriptThing::MsgIsHitByWithWeapon", this); return false; }
bool CScriptThing::MsgIsKicked() const { Log("CScriptThing::MsgIsKicked", this); return false; }
bool CScriptThing::MsgIsKilledBy(CCharString const &) const { Log("CScriptThing::MsgIsKilledBy", this); return false; }
bool CScriptThing::MsgIsKnockedOutBy(CCharString const &) const { Log("CScriptThing::MsgIsKnockedOutBy", this); return false; }
bool CScriptThing::MsgIsPresentedWithItem(CCharString &) const { Log("CScriptThing::MsgIsPresentedWithItem", this); return false; }
bool CScriptThing::MsgIsTalkedToBy(CCharString const &) const { Log("CScriptThing::MsgIsTalkedToBy", this); return false; }
bool CScriptThing::MsgIsTriggeredBy(CCharString const &) const { Log("CScriptThing::MsgIsTriggeredBy", this); return false; }
bool CScriptThing::MsgIsUsedBy(CCharString const &) const { Log("CScriptThing::MsgIsUsedBy", this); return false; }
bool CScriptThing::MsgOnCutSceneAnimEvent(CCharString &) const { Log("CScriptThing::MsgOnCutSceneAnimEvent", this); return false; }
bool CScriptThing::MsgOnMoralityChanged(long &) const { Log("CScriptThing::MsgOnMoralityChanged", this); return false; }
bool CScriptThing::MsgOpenedChest() const { Log("CScriptThing::MsgOpenedChest", this); return false; }
bool CScriptThing::MsgPerformedAnyAggressiveSpecialAbility() const { Log("CScriptThing::MsgPerformedAnyAggressiveSpecialAbility", this); return false; }
bool CScriptThing::MsgPerformedAnyNonAggressiveSpecialAbility() const { Log("CScriptThing::MsgPerformedAnyNonAggressiveSpecialAbility", this); return false; }
bool CScriptThing::MsgPerformedAnySpecialAbility() const { Log("CScriptThing::MsgPerformedAnySpecialAbility", this); return false; }
bool CScriptThing::MsgPerformedFlourish() const { Log("CScriptThing::MsgPerformedFlourish", this); return false; }
bool CScriptThing::MsgPerformedSpecialAbility(EHeroAbility) const { Log("CScriptThing::MsgPerformedSpecialAbility", this); return false; }
bool CScriptThing::MsgPerformedSuccessfulFlourish() const { Log("CScriptThing::MsgPerformedSuccessfulFlourish", this); return false; }
bool CScriptThing::MsgReceivedInventoryItem() const { Log("CScriptThing::MsgReceivedInventoryItem", this); return false; }
bool CScriptThing::MsgReceivedMoney(long &) const { Log("CScriptThing::MsgReceivedMoney", this); return false; }
bool CScriptThing::MsgTalkedToAnyone() const { Log("CScriptThing::MsgTalkedToAnyone", this); return false; }
CScriptThing CScriptThing::MsgWhoExpressedToMe() const { Log("CScriptThing::MsgWhoExpressedToMe", this); return *(const CScriptThing*)g_blob; }
CScriptThing CScriptThing::MsgWhoHitMe() const { Log("CScriptThing::MsgWhoHitMe", this); return *(const CScriptThing*)g_blob; }
CScriptThing CScriptThing::MsgWhoKilledMe() const { Log("CScriptThing::MsgWhoKilledMe", this); return *(const CScriptThing*)g_blob; }
CScriptThing CScriptThing::MsgWhoKnockedMeOut() const { Log("CScriptThing::MsgWhoKnockedMeOut", this); return *(const CScriptThing*)g_blob; }
CScriptThing CScriptThing::MsgWhoTalkedToMe() const { Log("CScriptThing::MsgWhoTalkedToMe", this); return *(const CScriptThing*)g_blob; }
void NTCScriptedControl::CActionTalkBase::OnActivate() { Log("NTCScriptedControl::CActionTalkBase::OnActivate", this); }
void NTCScriptedControl::CActionTalkToThing::OnActivate() { Log("NTCScriptedControl::CActionTalkToThing::OnActivate", this); }
void NTCScriptedControl::CActionTalkBase::OnAdd() { Log("NTCScriptedControl::CActionTalkBase::OnAdd", this); }
void NTCScriptedControl::CActionTalkBase::OnCleanup() { Log("NTCScriptedControl::CActionTalkBase::OnCleanup", this); }
void CScriptThing::SetActivationTriggerStatus(bool) { Log("CScriptThing::SetActivationTriggerStatus", this); }
void CScriptThing::SetAsUsable(bool) { Log("CScriptThing::SetAsUsable", this); }
void CScriptThing::SetDataString(CCharString const &) { Log("CScriptThing::SetDataString", this); }
void CScriptThing::SetFriendsWithEverythingFlag(bool) { Log("CScriptThing::SetFriendsWithEverythingFlag", this); }
void CScriptThing::SetToKillOnLevelUnload(bool) { Log("CScriptThing::SetToKillOnLevelUnload", this); }
void NTCScriptedControl::CActionTalkBase::Update() { Log("NTCScriptedControl::CActionTalkBase::Update", this); }
void NTCScriptedControl::CActionTalkToThing::Update() { Log("NTCScriptedControl::CActionTalkToThing::Update", this); }
void CScriptThing::UpdateThingAttachment() { Log("CScriptThing::UpdateThingAttachment", this); }
template<> void std::vector<CSubtitledMessage, std::allocator<CSubtitledMessage> >::_M_fill_insert(CSubtitledMessage *, unsigned int, CSubtitledMessage const &) { Log("std::vector<CSubtitledMessage, std::allocator<CSubtitledMessage> >::_M_fill_insert", this); }
extern "C" void __cdecl Unused() { CHECK(false); }                                  // functions and data that only the constructors of the file use
#pragma comment(linker, "/alternatename:?GetMessagesFromTextName@CSubtitledMessage@@SIXAAV?$CArray@VCSubtitledMessage@@@@PBD1W4ETextGroupSelectionMethod@@@Z=_Unused")
#pragma comment(linker, "/alternatename:?GetMessageFromTextIndex@CSubtitledMessage@@SI?AV1@KPBD@Z=_Unused")
#pragma comment(linker, "/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A=_Unused")
#pragma comment(linker, "/alternatename:?PGlobalSingleton@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0PAVCPlayerGui@@A=_Unused")

static void Test()
{
    for (int k = 0; k < 4; ++k) {
        char* memory = Memory(0); long* block = (long*)Info(1 + (k >> 1)); At<void*>(memory, 0x14) = block; 
        CHECK((((Any*)memory)->*Function())(k & 1) == memory); char want[256]; sprintf(want, "%s%saction-0 %s", "string-9c string-98 string-94 ", (k & 2) ? "" : "Release delete ", (k & 1) ? "delete " : ""); EXPECT(want);
        if (k & 2) CHECK(block[0] == 1);                                  // someone else still holds the script thing
    }
}

int main()
{
    Test();
    printf(g_fails ? "0071a550_TEST FAIL\n" : "CLandscapeBackgroundPatch_0071a550_TEST PASS\n");
    return g_fails ? 1 : 0;
}
