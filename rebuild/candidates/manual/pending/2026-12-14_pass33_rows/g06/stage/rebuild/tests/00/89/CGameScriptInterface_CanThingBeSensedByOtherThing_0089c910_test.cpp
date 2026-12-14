// Exercise the linked private member for every sense and invalid selectors.
namespace { struct SensedAddress; }
#define FABLE_RETAIL_SENSED_OWNER_PASS33
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#ifndef _MSC_VER
#define __fastcall
#define __cdecl
#define __stdcall
#define __int64 long long
#define __declspec(x)
#define FABLE_PORTABLE
#include <strings.h>
#define _stricmp strcasecmp
#endif
#define FABLE_RETAIL_PASS23_HOST_TEST_ABI
#define FABLE_RETAIL_STLP_HOST_TAGS_PASS23
#define FABLE_RETAIL_GFFASTONEOVERSQRT_HOST_BITS_PASS23
#define FABLE_RETAIL_CTCPHYSICSBASE_ORIGINAL_CTOR_PASS23
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CGAME_CORE_PASS23
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define private public
#define protected public
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_DOT_ORIGINAL_SCOPE_PASS23
#define FABLE_RETAIL_C3DVECTOR_SQUARED_MAGNITUDE_ORIGINAL_EXPR_PASS23
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_C3DVECTOR_SQUARE_ORIGINAL_FORMAL
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COMPONENT_CTOR
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COPY_FORMAL
#define FABLE_RETAIL_GFFASTONEOVERSQRT_ORIGINAL_UNION

#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPERCEIVETHING
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARENESS
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARE_CALLED
#define FABLE_RETAIL_SENSED_PASS23
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCPerceiveThing.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
#undef private
#include "engine/CGameScriptInterface.h"
#define private public
#include "engine/GFCos.h"

#include "engine/CWorld.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CPlayerManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CDisplayEngine.h"
#include "engine/CRightHandedSet.h"

#include "engine/C2DVector.h"
#include "engine/CRGBColour.h"

#include "engine/CGame.h"
#include "engine/CMainGameComponentInit.h"

#undef private
#undef protected
inline CBaseClass::CBaseClass(){}
inline CBaseClass::~CBaseClass(){}
inline CBaseClassNonCopyable::CBaseClassNonCopyable(){}
inline CBaseClassNonCopyable::~CBaseClassNonCopyable(){}
inline CBaseObject::CBaseObject():IntelligentPointer(0){}
inline CBaseObject::~CBaseObject(){}
inline CBaseIntelligentPointer::CBaseIntelligentPointer():PData(0){}
inline CBaseIntelligentPointer::~CBaseIntelligentPointer(){}
inline CCharString::CCharString():PStringData(0){}
inline CCharString::~CCharString(){}
inline CWideString::CWideString():PStringData(0){}
inline CWideString::~CWideString(){}
inline CTCBase::CTCBase(CThing& thing):ParentThing(&thing){}
inline CTCBase::~CTCBase(){}
inline CTCPhysicsBase::CTCPhysicsBase(CThing& thing):CTCBase(thing){}
inline CTCPhysicsBase::~CTCPhysicsBase(){}
inline CTCPerceiveThing::CTCPerceiveThing(CThing& thing):CTCBase(thing){}
inline CTCPerceiveThing::~CTCPerceiveThing(){}
inline CScriptThing::CScriptThing(){}
inline CScriptThing::~CScriptThing(){}
inline CGameScriptInterfaceBase::~CGameScriptInterfaceBase(){}
inline CGameScriptInterface::CGameScriptInterface(CMainGameComponent&,const CGameDefinitionManager&,CWorld&,CPlayerManager&,CDisplayEngine&){}
inline CGameScriptInterface::~CGameScriptInterface(){}
static const CThing* currentTarget;
static CThing* viewedThing;
static CThing* observerThing;
static const CScriptThing* viewedScript;
static bool viewedAlive,observerAlive;
static C3DVector viewedPos,observerPos,facing;
static float angle;
static unsigned aliveCalls,thingCalls,posCalls,facingCalls,radiusCalls;
inline const CThing* CTCPerceiveThing::GetPerceivedThing()const{return currentTarget;}
#ifndef FABLE_TEST_PERCEPTION_TIMER
inline bool CTCPerceiveThing::IsAwareOfThing()const{return AwarenessTimer!=0.0f;}
#endif
inline float CTCPerceiveThing::GetSoundRadius()const{++radiusCalls;return SoundRadius;}
inline float CTCPerceiveThing::GetSmellRadius()const{++radiusCalls;return SmellRadius;}
inline float CTCPerceiveThing::GetSightRadius()const{++radiusCalls;return SightRadius;}
inline float CTCPerceiveThing::GetExtendedSightRadius()const{++radiusCalls;return ExtendedSightRadius;}
inline float CTCPerceiveThing::GetFOV()const{return angle;}
inline C3DVector CTCPhysicsBase::GetFacingVector()const{++facingCalls;return facing;}
inline CThing* CScriptThing::GetPThing()const{++thingCalls;return this==viewedScript?viewedThing:observerThing;}
inline bool CScriptThing::IsAlive()const{++aliveCalls;return this==viewedScript?viewedAlive:observerAlive;}
inline const C3DVector& CThing::GetPos()const{++posCalls;return this==viewedThing?viewedPos:observerPos;}
class FixturePhysics:public CTCPhysicsBase{public:FixturePhysics(CThing& t):CTCPhysicsBase(t){}
CCharString GetClassTypeName()const{abort();}};
unsigned long GFastOneOverSqrtTable[128];

inline CGame::CGame():CurrentGameComponent(0),Quit(false){}
inline CGame::~CGame(){}
inline CGameComponent::CGameComponent(CGame&g):Quit(false),Running(false),Game(g){}
inline CGameComponent::~CGameComponent(){}
inline CMainGameComponent::CMainGameComponent(CGame&g,const CMainGameComponentInit&):CGameComponent(g){}
inline CMainGameComponent::~CMainGameComponent(){}
inline CMainGameComponentInit::CMainGameComponentInit(){}
inline CMainGameComponentInit::~CMainGameComponentInit(){}
inline CInitBaseClass::CInitBaseClass():Valid(false){}
inline CInitBaseClass::~CInitBaseClass(){}
inline CGameDefinitionManager::CGameDefinitionManager(){}
inline CGameDefinitionManager::~CGameDefinitionManager(){}

inline CDefinitionManager::~CDefinitionManager(){}
inline CResourceList::~CResourceList(){}

inline CResource::~CResource(){}
inline CResource::CResource():ResourceList(0),PrevResource(0),NextResource(0),ResourceSize(0),LastUsedFrame(0){IVRefCount=1;}
inline CFailedAllocationHandler::~CFailedAllocationHandler(){}

inline void CBaseObject::Validate() const { abort(); }
inline void CClass::Save(CCharString&) { abort(); }
inline void CTCBase::OnSerialise(CPersistContext&, bool) { abort(); }
inline void CTCBase::OnRemove() { abort(); }
inline void CTCBase::ConstructFromParams(const CTCParamsBase&) { abort(); }
inline void CTCBase::OnCreate() { abort(); }
inline void CTCBase::InitialActivate() { abort(); }
inline void CTCBase::OnInitialActivate() { abort(); }
inline void CTCBase::RenderUpdate(float) { abort(); }
inline bool CTCBase::HasFrameUpdate() const { abort(); }
inline void CTCBase::FrameUpdate() { abort(); }
inline void CTCBase::BulletTimeFrameUpdate() { abort(); }
inline void CTCBase::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) { abort(); }
inline void CTCBase::Copy(const CTCBase&) { abort(); }
inline void CTCBase::OnDie() { abort(); }
inline void CTCBase::OnKill() { abort(); }
inline void CTCBase::OnLevelUnload() { abort(); }
inline void CTCBase::OnSetInLimbo(bool) { abort(); }
inline bool CTCBase::Validate(CCharString&) const { abort(); }
inline bool CTCBase::IsFreeForDeletion() const { abort(); }
inline bool CTCBase::IsSerialiseCreatable() const { abort(); }
inline bool CTCBase::IsSerialisableForHeroState() const { abort(); }
inline bool CTCBase::IsComponentSerialisable() const { abort(); }
inline bool CTCBase::IsDriver() const { abort(); }
inline bool CTCBase::IsCopyable() const { abort(); }
inline void CTCBase::GlobalUpdate(bool) { abort(); }
inline void CTCBase::HandleMessage(const NTCMessages::CMessageBase&) { abort(); }
inline ETCInterfaceType CTCPhysicsBase::GetInterfaceType() const { abort(); }
inline C2DVector CTCPhysicsBase::GetOffsetVector() const { abort(); }
inline C3DVector CTCPhysicsBase::GetOffsetVector3D() const { abort(); }
inline void CTCPhysicsBase::SetPosition(const C3DVector &) { abort(); }
inline void CTCPhysicsBase::ResetPosition(const C3DVector &) { abort(); }
inline void CTCPhysicsBase::ResetRHSet(const CRightHandedSet &) { abort(); }
inline void CTCPhysicsBase::SetPositionToNavigateTo(const C3DVector &) { abort(); }
inline void CTCPhysicsBase::SetForcedToMovePos(const C3DVector &,bool) { abort(); }
inline void CTCPhysicsBase::ResetMovementState() { abort(); }
inline void CTCPhysicsBase::EnablePhysics(bool) { abort(); }
inline bool CTCPhysicsBase::IsPhysicsEnabled() const { abort(); }
inline void CTCPhysicsBase::EnableGravity(bool) { abort(); }
inline bool CTCPhysicsBase::IsGravityEnabled() const { abort(); }
inline void CTCPhysicsBase::EnableNavigator(bool) { abort(); }
inline bool CTCPhysicsBase::IsNavigationEnabled() const { abort(); }
inline bool CTCPhysicsBase::HasNavigationLayers() const { abort(); }
inline void CTCPhysicsBase::SetInteractionFlags(long) { abort(); }
inline void CTCPhysicsBase::ReturnToDefaultInteractionFlags() { abort(); }
inline void CTCPhysicsBase::OnDroppedFromUpdateList() { abort(); }
inline void CTCPhysicsBase::OnAddedToUpdateList() { abort(); }
inline bool CTCPhysicsBase::IsAlwaysFacingMovementDirection() const { abort(); }
inline bool CTCPhysicsBase::IsAffectedByGravity() const { abort(); }
inline bool CTCPhysicsBase::IsAffectedByAir() const { abort(); }
inline bool CTCPhysicsBase::IsAffectedByWind() const { abort(); }
inline bool CTCPhysicsBase::IsAngledWithGround() const { abort(); }
inline bool CTCPhysicsBase::IsImmoveable() const { abort(); }
inline bool CTCPhysicsBase::IsOnAnySurface() const { abort(); }
inline bool CTCPhysicsBase::IsOnAnyStationarySurface() const { abort(); }
inline bool CTCPhysicsBase::IsOnMeshSurface() const { abort(); }
inline bool CTCPhysicsBase::IsOnGroundSurface() const { abort(); }
inline bool CTCPhysicsBase::CanCollideWithThings() const { abort(); }
inline bool CTCPhysicsBase::CanCollideWithThingsOneWay() const { abort(); }
inline bool CTCPhysicsBase::CanCollideWithLandscape() const { abort(); }
inline bool CTCPhysicsBase::CanInteractWithThings() const { abort(); }
inline bool CTCPhysicsBase::IsExcludingCreatures() const { abort(); }
inline bool CTCPhysicsBase::IsPhysicsMeshImpassable() const { abort(); }
inline float CTCPhysicsBase::GetFacingAngleXY() const { abort(); }
inline float CTCPhysicsBase::GetFacingAngleYZ() const { abort(); }
inline float CTCPhysicsBase::GetFacingAngleXZ() const { abort(); }
inline void CTCPhysicsBase::SetFacingAngleXY(float) { abort(); }
inline void CTCPhysicsBase::SetFacingAngleYZ(float) { abort(); }
inline void CTCPhysicsBase::SetFacingAngleXZ(float) { abort(); }
inline C3DVector CTCPhysicsBase::GetFacingVector(float) const { abort(); }
inline const CRightHandedSet & CTCPhysicsBase::GetRHSet() const { abort(); }
inline CRightHandedSet CTCPhysicsBase::GetRHSet(float) const { abort(); }
inline const CRightHandedSet & CTCPhysicsBase::GetLastRHSet() const { abort(); }
inline void CTCPhysicsBase::SetFacingAnglesFromRHSet(const CRightHandedSet &) { abort(); }
inline void CTCPhysicsBase::SetRHSet(const CRightHandedSet &) { abort(); }
inline C3DVector CTCPhysicsBase::GetImpulse() const { abort(); }
inline void CTCPhysicsBase::SetRHSetAsFlushOnNormal(const C3DVector &) { abort(); }
inline void CTCPhysicsBase::SetRHSetAsFlushOnGround() { abort(); }
inline float CTCPhysicsBase::GetRenderZOffset(float) const { abort(); }
inline void CTCPhysicsBase::ResetInterpolation() { abort(); }
inline void CTCPhysicsBase::ApplyControlledImpulse(const C3DVector &) { abort(); }
inline void CTCPhysicsBase::ApplyControlledAcceleration(const C3DVector &,float) { abort(); }
inline bool CTCPhysicsBase::IsPushableByHero() const { abort(); }
inline void CTCPhysicsBase::SetAsPushableByHero(bool) { abort(); }
inline void CTCPhysicsBase::FrameUpdate() { abort(); }
inline bool CTCPhysicsBase::HasFrameUpdate() const { abort(); }
inline void CTCPhysicsBase::SetPhysicsMeshBankIndex(long) { abort(); }
inline void CTCPhysicsBase::SetScaleFromOwner() { abort(); }
inline void CTCPhysicsBase::ConstructFromParams(const CTCParamsBase &) { abort(); }
inline void CTCPhysicsBase::OnCreate() { abort(); }
inline void CTCPhysicsBase::InitialActivate() { abort(); }
inline void CTCPhysicsBase::Move() { abort(); }
inline bool CTCPhysicsBase::DrawGetPhysicsDebugInfo(CThingPhysicalDebugInfo &) const { abort(); }
inline void CTCPhysicsBase::OnSerialise(CPersistContext &,bool) { abort(); }
inline bool CTCPhysicsBase::IsComponentSerialisable() const { abort(); }
inline bool CTCPhysicsBase::IsSerialisableForHeroState() const { abort(); }
inline bool CTCPhysicsBase::IsCopyable() const { abort(); }
inline void CTCPhysicsBase::FillPhysicsDebugInfoForSelf(CPhysicsDebugInfo &) const { abort(); }
inline bool CTCPhysicsBase::HasCollidedWithThingFromTo(const CTCPhysicsBase &,const C3DVector &,const C3DVector &,CPhysicsCollideResponse &) const { abort(); }
inline bool CTCPhysicsBase::HasCollidedWithThingAt(const CTCPhysicsBase &,const C3DVector &,CPhysicsCollideResponse &) const { abort(); }
inline bool CTCPhysicsBase::HasCollidedWithLandscapeAt(const C3DVector &,CPhysicsCollideResponse &) const { abort(); }
inline const CThingPhysicsMeshInfo * CTCPhysicsBase::GetPhysicsMeshInfo() const { abort(); }
inline void CTCPhysicsBase::UpdateInterpolation() { abort(); }
inline void CTCPhysicsBase::UpdateOldRHSet() { abort(); }
inline void CTCPhysicsBase::UpdateOldPos() { abort(); }
inline ETCInterfaceType CTCPerceiveThing::GetInterfaceType() const { abort(); }
inline CCharString CTCPerceiveThing::GetClassTypeName() const { abort(); }
inline void CTCPerceiveThing::OnCreate() { abort(); }
inline void CTCPerceiveThing::FrameUpdate() { abort(); }
inline void CTCPerceiveThing::BulletTimeFrameUpdate() { abort(); }
inline bool CTCPerceiveThing::HasFrameUpdate() const { abort(); }
inline void CTCPerceiveThing::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) { abort(); }
inline void CTCPerceiveThing::OnKill() { abort(); }
inline void CTCPerceiveThing::OnLevelUnload() { abort(); }
inline void CTCPerceiveThing::OnSetInLimbo(bool) { abort(); }
inline const CCharString& CScriptThing::GetName() const { abort(); }
inline CCharString CScriptThing::GetDefName() const { abort(); }
inline CCharString CScriptThing::GetDataString() const { abort(); }
inline void CScriptThing::SetDataString(const CCharString&) { abort(); }
inline C3DVector CScriptThing::GetFocalPos() const { abort(); }
inline const C3DVector& CScriptThing::GetPos() const { abort(); }
inline C3DVector CScriptThing::GetHomePos() const { abort(); }
inline CCharString CScriptThing::GetCurrentMapName() const { abort(); }
inline CCharString CScriptThing::GetHomeMapName() const { abort(); }
inline float CScriptThing::GetAngleXY() const { abort(); }
inline FableNScriptUInt64 CScriptThing::GetPThingUniqueID() const { abort(); }
inline EAIStateGroupType CScriptThing::GetCurrentStateGroupType() const { abort(); }
inline EScriptAIPriority CScriptThing::GetCurrentScriptPriority() const { abort(); }
inline bool CScriptThing::IsSneaking() const { abort(); }
inline bool CScriptThing::IsAwareOfHero() const { abort(); }
inline bool CScriptThing::MsgIsTriggeredBy(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsKilledBy(const CCharString&) const { abort(); }
inline CScriptThing CScriptThing::MsgWhoKilledMe() const { abort(); }
inline bool CScriptThing::MsgIsUsedBy(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsHitBy(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsHitByWithFlourish(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsHitByWithDecapitate(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsHitByWithWeapon(const CCharString&, const CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsHitByWithProjectileWeapon(const CCharString&, float&) const { abort(); }
inline CScriptThing CScriptThing::MsgWhoHitMe() const { abort(); }
inline bool CScriptThing::MsgIsTalkedToBy(const CCharString&) const { abort(); }
inline CScriptThing CScriptThing::MsgWhoTalkedToMe() const { abort(); }
inline bool CScriptThing::MsgExpressionPerformedTo(CCharString&) const { abort(); }
inline CScriptThing CScriptThing::MsgWhoExpressedToMe() const { abort(); }
inline long CScriptThing::MsgHowLongWasExpressionPerformed() const { abort(); }
inline bool CScriptThing::MsgIsKnockedOutBy(const CCharString&) const { abort(); }
inline CScriptThing CScriptThing::MsgWhoKnockedMeOut() const { abort(); }
inline bool CScriptThing::MsgReceivedMoney(long&) const { abort(); }
inline bool CScriptThing::MsgIsPresentedWithItem(CCharString&) const { abort(); }
inline bool CScriptThing::MsgReceivedInventoryItem() const { abort(); }
inline bool CScriptThing::MsgPerformedSpecialAbility(EHeroAbility) const { abort(); }
inline bool CScriptThing::MsgPerformedAnySpecialAbility() const { abort(); }
inline bool CScriptThing::MsgPerformedAnyAggressiveSpecialAbility() const { abort(); }
inline bool CScriptThing::MsgPerformedAnyNonAggressiveSpecialAbility() const { abort(); }
inline bool CScriptThing::MsgIsHitBySpecialAbilityFrom(EHeroAbility, const CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsHitByAnyAggressiveSpecialAbilityFrom(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsHitByAnyNonAggressiveSpecialAbilityFrom(const CCharString&) const { abort(); }
inline bool CScriptThing::MsgOpenedChest() const { abort(); }
inline bool CScriptThing::MsgHitEnemyWithMeleeWeapon() const { abort(); }
inline bool CScriptThing::MsgHitFriendWithMeleeWeapon() const { abort(); }
inline bool CScriptThing::MsgHitEnemyWithRangedWeapon() const { abort(); }
inline bool CScriptThing::MsgHitFriendWithRangedWeapon() const { abort(); }
inline bool CScriptThing::MsgHitEnemyWithBareHands() const { abort(); }
inline bool CScriptThing::MsgHitFriendWithBareHands() const { abort(); }
inline bool CScriptThing::MsgAttackedWithMeleeWeaponWithoutHittingAnything() const { abort(); }
inline bool CScriptThing::MsgAttackedWithBareHandsWithoutHittingAnything() const { abort(); }
inline bool CScriptThing::MsgTalkedToAnyone() const { abort(); }
inline bool CScriptThing::MsgGetThingsKilled(std::vector<unsigned long,std::allocator<unsigned long> >&) const { abort(); }
inline bool CScriptThing::MsgPerformedFlourish() const { abort(); }
inline bool CScriptThing::MsgPerformedSuccessfulFlourish() const { abort(); }
inline bool CScriptThing::MsgOnMoralityChanged(long&) const { abort(); }
inline bool CScriptThing::MsgOnCutSceneAnimEvent(CCharString&) const { abort(); }
inline bool CScriptThing::MsgIsKicked() const { abort(); }
inline bool CScriptThing::IsUnconscious() const { abort(); }
inline bool CScriptThing::IsUsable() const { abort(); }
inline bool CScriptThing::IsBeingCarriedBy(const CCharString&) const { abort(); }
inline bool CScriptThing::IsOpenDoor() const { abort(); }
inline bool CScriptThing::IsSummonedCreature() const { abort(); }
inline void CScriptThing::SetAsUsable(bool) { abort(); }
inline void CScriptThing::SetFriendsWithEverythingFlag(bool) { abort(); }
inline bool CScriptThing::GetActivationTriggerStatus() const { abort(); }
inline void CScriptThing::SetActivationTriggerStatus(bool) { abort(); }
inline void CScriptThing::SetToKillOnLevelUnload(bool) { abort(); }
inline void CScriptThing::UpdateThingAttachment() { abort(); }
inline void CScriptThing::IncrementScriptCounter() { abort(); }
inline void CScriptThing::DecrementScriptCounter() { abort(); }
inline long CScriptThing::GetScriptCounter() { abort(); }
inline bool CScriptThing::IsDead() const { abort(); }
inline bool CScriptThing::IsNull() const { abort(); }
inline bool CScriptThing::IsEqualTo(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::Error(const CCharString&, const CCharString&, const CCharString&, unsigned long) const { abort(); }
inline void CGameScriptInterface::TraceMessage(const CCharString&) const { abort(); }
inline void CGameScriptInterface::Validate() const { abort(); }
inline void CGameScriptInterface::SetDebugCameraType(long) const { abort(); }
inline void CGameScriptInterface::DeactivateBoastUi() const { abort(); }
inline bool CGameScriptInterface::IsXbox() const { abort(); }
inline void CGameScriptInterface::NewScriptFrame() const { abort(); }
inline bool CGameScriptInterface::StartScriptingEntity(const CScriptThing&, CScriptGameResourceObjectScriptedThingBase&, EScriptAIPriority) { abort(); }
inline bool CGameScriptInterface::IsEntityUnderScriptedControl(const CScriptThing&) const { abort(); }
inline bool CGameScriptInterface::IsActiveThreadTerminating() const { abort(); }
inline bool CGameScriptInterface::IsLevelLoaded(const CCharString&) const { abort(); }
inline bool CGameScriptInterface::IsRegionLoaded(const CCharString&) const { abort(); }
inline bool CGameScriptInterface::IsRegionLoadedAndPreloaded(const CCharString&) const { abort(); }
inline bool CGameScriptInterface::IsRegionDefLoaded(const CCharString&) const { abort(); }
inline const CCharString& CGameScriptInterface::GetRegionName() const { abort(); }
inline bool CGameScriptInterface::MsgIsLevelLoaded(const CCharString&) const { abort(); }
inline bool CGameScriptInterface::MsgIsLevelUnloaded(const CCharString&) const { abort(); }
inline bool CGameScriptInterface::MsgOnLevelLoaded(std::list<CCharString,std::allocator<CCharString> >&) const { abort(); }
inline bool CGameScriptInterface::MsgOnLevelUnloaded(std::list<CCharString,std::allocator<CCharString> >&) const { abort(); }
inline bool CGameScriptInterface::MsgIsRegionLoaded(const CCharString&) const { abort(); }
inline bool CGameScriptInterface::MsgIsRegionUnloaded(const CCharString&) const { abort(); }
inline bool CGameScriptInterface::MsgOnRegionLoaded(CCharString&) const { abort(); }
inline bool CGameScriptInterface::MsgOnRegionUnloaded(CCharString&) const { abort(); }
inline bool CGameScriptInterface::MsgOnRegionPreunload(CCharString&) const { abort(); }
inline bool CGameScriptInterface::MsgOnQuestCompleted(const CCharString&) const { abort(); }
inline bool CGameScriptInterface::MsgOnAnyQuestCompleted(CCharString&) const { abort(); }
inline bool CGameScriptInterface::MsgOnQuestFailed(const CCharString&) const { abort(); }
inline bool CGameScriptInterface::MsgOnQuestCompletedBeforeScreenShown(const CCharString&) const { abort(); }
inline bool CGameScriptInterface::MsgOnQuestFailedBeforeScreenShown(const CCharString&) const { abort(); }
inline bool CGameScriptInterface::MsgOnQuestAccepted(CCharString&) const { abort(); }
inline bool CGameScriptInterface::MsgOnFeatAccepted(long&) const { abort(); }
inline bool CGameScriptInterface::MsgIsBoastMade(long) const { abort(); }
inline bool CGameScriptInterface::MsgOnBoastMade(long&, CCharString&) const { abort(); }
inline bool CGameScriptInterface::MsgOnBoastsMade(std::vector<std::pair<long,CCharString>,std::allocator<std::pair<long,CCharString> > >&) const { abort(); }
inline void CGameScriptInterface::RemoveBoastMessage() const { abort(); }
inline bool CGameScriptInterface::IsQuestStartScreenActive(CCharString&) const { abort(); }
inline bool CGameScriptInterface::MsgOnLeavingQuestStartScreen(CCharString&) const { abort(); }
inline bool CGameScriptInterface::MsgOnLeavingExperienceSpendingScreen() const { abort(); }
inline long CGameScriptInterface::MsgIsQuestionAnsweredYesOrNo() const { abort(); }
inline bool CGameScriptInterface::MsgIsGameInfoClickedPast() const { abort(); }
inline bool CGameScriptInterface::MsgIsTutorialClickedPast() const { abort(); }
inline bool CGameScriptInterface::MsgIsActionModeButtonPressed() const { abort(); }
inline bool CGameScriptInterface::MsgOnExpressionPerformed(CCharString&) const { abort(); }
inline bool CGameScriptInterface::MsgIsCutSceneSkipped() const { abort(); }
inline void CGameScriptInterface::RemoveAllCutSceneSkippedMessages() const { abort(); }
inline bool CGameScriptInterface::MsgOnHeroHairTypeChanged(EClothingCoversArea, CCharString&) const { abort(); }
inline bool CGameScriptInterface::MsgOnHeroUsedTeleporter(CCharString&) const { abort(); }
inline bool CGameScriptInterface::MsgOnHeroUsedGuildSeal() const { abort(); }
inline bool CGameScriptInterface::MsgOnGameSavedManually() const { abort(); }
inline bool CGameScriptInterface::MsgOnHeroSlept(bool&) const { abort(); }
inline bool CGameScriptInterface::MsgOnHeroFiredRangedWeapon() const { abort(); }
inline bool CGameScriptInterface::MsgOnHeroCastSpell(EHeroAbility&) const { abort(); }
inline bool CGameScriptInterface::MsgOnHeroPickedPocket(CScriptThing&) const { abort(); }
inline bool CGameScriptInterface::MsgOnHeroPickedLock(CScriptThing&) const { abort(); }
inline bool CGameScriptInterface::MsgOnFishingGameFinished(CScriptThing&) const { abort(); }
inline bool CGameScriptInterface::MsgOnTavernGameFinished(const CScriptThing&) const { abort(); }
inline bool CGameScriptInterface::MsgOnHeroRewardedWithItemsFrom(CCharString&) const { abort(); }
inline bool CGameScriptInterface::MsgOnChestOpeningCancelled() const { abort(); }
inline void CGameScriptInterface::DontPopulateNextLoadedRegion() const { abort(); }
inline void CGameScriptInterface::GetWanderingPopulationScriptDefNameInCurrentRegion(CCharString&) const { abort(); }
inline void CGameScriptInterface::GetWanderingPopulationScriptDefNameInRegion(const CCharString&, CCharString&) const { abort(); }
inline bool CGameScriptInterface::IsHeroAllowedHenchmenInCurrentRegion() const { abort(); }
inline bool CGameScriptInterface::IsHeroAllowedHenchmenInRegion(const CCharString&) const { abort(); }
inline void CGameScriptInterface::PostAddScriptedEntities() const { abort(); }
inline bool CGameScriptInterface::IsPlayerHoldingUnsheatheRangedWeaponButton() const { abort(); }
inline bool CGameScriptInterface::IsPlayerHoldingLockTargetButton() const { abort(); }
inline bool CGameScriptInterface::IsPlayerHoldingFireRangedWeaponButton() const { abort(); }
inline bool CGameScriptInterface::IsPlayerHoldingFirstPersonTargetingButton() const { abort(); }
inline bool CGameScriptInterface::IsHeroInProjectileWeaponMode() const { abort(); }
inline CScriptThing& CGameScriptInterface::GetHero() { abort(); }
inline CScriptThing CGameScriptInterface::GetHeroTargetedThing() const { abort(); }
inline CScriptThing CGameScriptInterface::GetThingWithScriptName(const CCharString&, const CCharString&) const { abort(); }
inline CScriptThing CGameScriptInterface::GetThingWithScriptName(const CCharString&) const { abort(); }
inline CScriptThing CGameScriptInterface::GetRandomThingWithScriptName(const CCharString&) const { abort(); }
inline long CGameScriptInterface::GetAllThingsWithScriptName(const CCharString&, std::vector<CScriptThing,std::allocator<CScriptThing> >&) const { abort(); }
inline long CGameScriptInterface::GetAllCreaturesInAreaWithScriptName(const CCharString&, const C3DVector&, float, std::vector<CScriptThing,std::allocator<CScriptThing> >&) const { abort(); }
inline CScriptThing CGameScriptInterface::GetNearestWithScriptName(const CScriptThing&, const CCharString&) const { abort(); }
inline CScriptThing CGameScriptInterface::GetFurthestWithScriptName(const CScriptThing&, const CCharString&) const { abort(); }
inline long CGameScriptInterface::GetAllThingsWithDefNameByDistanceFrom(const CScriptThing&, const CCharString&, std::vector<CScriptThing,std::allocator<CScriptThing> >&) const { abort(); }
inline long CGameScriptInterface::GetAllThingsWithDefName(const CCharString&, std::vector<CScriptThing,std::allocator<CScriptThing> >&) const { abort(); }
inline CScriptThing CGameScriptInterface::GetNearestWithDefName(const CScriptThing&, const CCharString&) const { abort(); }
inline CScriptThing CGameScriptInterface::GetFurthestWithDefName(const CScriptThing&, const CCharString&) const { abort(); }
inline CScriptThing CGameScriptInterface::GetThingWithUID(unsigned long long) const { abort(); }
inline long CGameScriptInterface::GetAllCreaturesExcludingHero(std::vector<CScriptThing,std::allocator<CScriptThing> >&) const { abort(); }
inline long CGameScriptInterface::GetAllThingsInLevel(const CCharString&, std::vector<CScriptThing,std::allocator<CScriptThing> >&) const { abort(); }
inline bool CGameScriptInterface::IsThingWithThisUIDAlive(unsigned long long) const { abort(); }
inline long CGameScriptInterface::RegisterTimer() { abort(); }
inline void CGameScriptInterface::DeregisterTimer(long) { abort(); }
inline void CGameScriptInterface::SetTimer(long, long) { abort(); }
inline long CGameScriptInterface::GetTimer(long) const { abort(); }
inline CScriptThing CGameScriptInterface::CreateCreature(const CCharString&, const C3DVector&, const CCharString&, bool) const { abort(); }
inline CScriptThing CGameScriptInterface::CreateCreatureNearby(const CCharString&, const C3DVector&, float, const CCharString&, bool) const { abort(); }
inline CScriptThing CGameScriptInterface::CreateCreatureOnEntity(const CCharString&, const CScriptThing&, const CCharString&) const { abort(); }
inline CScriptThing CGameScriptInterface::TurnCreatureInto(const CScriptThing&, const CCharString&) const { abort(); }
inline void CGameScriptInterface::SetCreatureCreationDelayFrames(long) { abort(); }
inline void CGameScriptInterface::ResetCreatureCreationDelayFrames() { abort(); }
inline CScriptThing CGameScriptInterface::CreateObject(const CCharString&, const C3DVector&, const CCharString&) const { abort(); }
inline CScriptThing CGameScriptInterface::CreateObject(const CCharString&, const C3DVector&, float, const CCharString&) const { abort(); }
inline CScriptThing CGameScriptInterface::CreateObjectOnEntity(const CCharString&, const CScriptThing&, const CCharString&) const { abort(); }
inline CScriptThing CGameScriptInterface::CreateEffect(const CCharString&, const CScriptThing&, const CCharString&, const CCharString&, bool, bool) const { abort(); }
inline CScriptThing CGameScriptInterface::CreateEffect(const CCharString&, const C3DVector&, const CCharString&, float, bool, bool) const { abort(); }
inline CScriptThing CGameScriptInterface::CreateLight(const C3DVector&, const CRGBColour&, const CCharString&, float, float, bool) const { abort(); }
inline CScriptThing CGameScriptInterface::CreateExperienceOrb(const C3DVector&, long) const { abort(); }
inline CScriptThing CGameScriptInterface::CreateExplosion(const CCharString&, const C3DVector&, const C3DVector*, CCharString) const { abort(); }
inline CScriptThing CGameScriptInterface::CreatePhysicalBarrier(float, const C3DVector&, const C3DVector*, CCharString) const { abort(); }
inline CScriptThing CGameScriptInterface::CreateRumble(const C3DVector&, float, float, CCharString) const { abort(); }
inline void CGameScriptInterface::ClearAllRumbles() const { abort(); }
inline void CGameScriptInterface::RemoveThing(const CScriptThing&, bool, bool) const { abort(); }
inline void CGameScriptInterface::ShowOnScreenMessage(const CCharString&, float) const { abort(); }
inline void CGameScriptInterface::ShowOnScreenMessage(const CCharString&, const CCharString&, const CCharString&, float) const { abort(); }
inline void CGameScriptInterface::ShowOnScreenMessage(const C2DVector&, const CCharString&, const CRGBColour&, const CCharString&) const { abort(); }
inline void CGameScriptInterface::AddScreenMessage(const CCharString&, ETextGroupSelectionMethod) const { abort(); }
inline void CGameScriptInterface::AddScreenTitleMessage(const CCharString&, float, bool) const { abort(); }
inline void CGameScriptInterface::GiveHeroYesNoQuestion(const CCharString&, const CCharString&, const CCharString&, const CCharString&, bool) const { abort(); }
inline void CGameScriptInterface::DisplayGameInfo(const CCharString&) const { abort(); }
inline void CGameScriptInterface::DisplayGameInfoText(const CWideString&) const { abort(); }
inline bool CGameScriptInterface::IsSafeToDisplayGameInfo() const { abort(); }
inline bool CGameScriptInterface::DisplayTutorial(ETutorialCategory) const { abort(); }
inline bool CGameScriptInterface::IsTutorialSystemEnabled() const { abort(); }
inline void CGameScriptInterface::GiveHeroWeapon(const CCharString&, bool) const { abort(); }
inline void CGameScriptInterface::GiveHeroObject(const CCharString&, long, bool) const { abort(); }
inline void CGameScriptInterface::SetWeaponAsHerosActiveWeapon(const CCharString&) const { abort(); }
inline void CGameScriptInterface::GiveHeroItem(const CScriptThing&) const { abort(); }
inline bool CGameScriptInterface::GiveHeroItemsFromContainer(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::TakeObjectFromHero(const CCharString&) const { abort(); }
inline void CGameScriptInterface::GiveHeroGold(long) const { abort(); }
inline long CGameScriptInterface::GetHeroGold() const { abort(); }
inline void CGameScriptInterface::GiveHeroExperience(long) const { abort(); }
inline void CGameScriptInterface::SetHeroAbleToGainExperience(bool) const { abort(); }
inline void CGameScriptInterface::SheatheHeroWeapons() const { abort(); }
inline void CGameScriptInterface::SetHeroWillAsUsable(bool) const { abort(); }
inline void CGameScriptInterface::SetHeroWeaponsAsUsable(bool) const { abort(); }
inline void CGameScriptInterface::SetWeaponOutCrimeEnabled(bool) const { abort(); }
inline void CGameScriptInterface::SetGuardsIgnoreCrimes(bool) const { abort(); }
inline void CGameScriptInterface::RemoveAllHeroWeapons() const { abort(); }
inline bool CGameScriptInterface::IsReportedOrUnreportedCrimeKnown(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::ConfiscateAllHeroItems() const { abort(); }
inline void CGameScriptInterface::ConfiscateAllHeroWeapons() const { abort(); }
inline void CGameScriptInterface::ConfiscateItemsOfTypeFromHero(const CCharString&) const { abort(); }
inline void CGameScriptInterface::ReturnAllConfiscatedItemsToHero() const { abort(); }
inline bool CGameScriptInterface::GiveHeroTutorial(ETutorialCategory) const { abort(); }
inline void CGameScriptInterface::MakeHeroCarryItemInHand(const CCharString&) const { abort(); }
inline void CGameScriptInterface::MakeHeroCarryItemInHand(const CScriptThing&, bool, bool) const { abort(); }
inline void CGameScriptInterface::AddTattooToHero(const CCharString&) const { abort(); }
inline void CGameScriptInterface::GiveHeroAbility(EHeroAbility, bool) const { abort(); }
inline bool CGameScriptInterface::IsPlayerZTargetingThing(const CScriptThing&) const { abort(); }
inline bool CGameScriptInterface::IsPlayerCreatureBlocking() const { abort(); }
inline bool CGameScriptInterface::IsPlayerCreatureReadyToFireProjectileWeapon(float&) const { abort(); }
inline long CGameScriptInterface::GetPlayerCreatureCombatMultiplier() const { abort(); }
inline long CGameScriptInterface::GetPlayerCreatureCombatMultiplierRunningNumHits() const { abort(); }
inline void CGameScriptInterface::ResetPlayerCreatureCombatMultiplier() const { abort(); }
inline bool CGameScriptInterface::IsPlayerCreatureFlourishEnabled() const { abort(); }
inline void CGameScriptInterface::SetPlayerCreatureOnlyTarget(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::ResetPlayerCreatureOnlyTarget() const { abort(); }
inline void CGameScriptInterface::RespawnHero(bool) const { abort(); }
inline void CGameScriptInterface::GiveHeroMorality(float) const { abort(); }
inline float CGameScriptInterface::GetHeroMorality() const { abort(); }
inline EMorality CGameScriptInterface::GetHeroMoralityCategory() const { abort(); }
inline void CGameScriptInterface::ChangeHeroMoralityDueToTheft() const { abort(); }
inline void CGameScriptInterface::ChangeHeroMoralityDueToPicklock() const { abort(); }
inline void CGameScriptInterface::GiveHeroRenownPoints(long) const { abort(); }
inline long CGameScriptInterface::GetHeroRenownLevel() const { abort(); }
inline bool CGameScriptInterface::IsHeroRenownLevelFull() const { abort(); }
inline void CGameScriptInterface::IncreaseHeroRenownLevel() const { abort(); }
inline long CGameScriptInterface::GetHeroStrengthLevel() const { abort(); }
inline long CGameScriptInterface::GetHeroSkillLevel() const { abort(); }
inline long CGameScriptInterface::GetHeroWillLevel() const { abort(); }
inline long CGameScriptInterface::GetHeroStatLevel(EHeroTrainableStatType) const { abort(); }
inline long CGameScriptInterface::GetHeroStatMax(EHeroTrainableStatType) const { abort(); }
inline void CGameScriptInterface::SetHeroAge(float) const { abort(); }
inline float CGameScriptInterface::GetHeroAge() const { abort(); }
inline void CGameScriptInterface::SetHeroAsTeenager(bool) const { abort(); }
inline void CGameScriptInterface::SetHeroAsApprentice(bool) const { abort(); }
inline float CGameScriptInterface::GetDistanceHeroCanBeHeardFrom() const { abort(); }
inline long CGameScriptInterface::GetHeroRoughExperienceLevel() const { abort(); }
inline long CGameScriptInterface::GetHeroExperienceAvailableToSpend() const { abort(); }
inline float CGameScriptInterface::GetHeroFatness() const { abort(); }
inline float CGameScriptInterface::GetHeroScariness() const { abort(); }
inline float CGameScriptInterface::GetHeroAttractiveness() const { abort(); }
inline float CGameScriptInterface::GetHeroWillEnergyLevel() const { abort(); }
inline void CGameScriptInterface::SetHeroWillEnergyLevel(float) const { abort(); }
inline void CGameScriptInterface::SetHeroWillEnergyAsAbleToRefill(bool) const { abort(); }
inline long CGameScriptInterface::GetNumberOfItemsOfTypeInInventory(const CCharString&) const { abort(); }
inline bool CGameScriptInterface::IsObjectInThingsPossession(const CCharString&, const CScriptThing&) const { abort(); }
inline bool CGameScriptInterface::IsHeroHandLampLit() const { abort(); }
inline void CGameScriptInterface::SetHeroHandLampAsLit(bool) const { abort(); }
inline bool CGameScriptInterface::IsWearingClothingItem(const CScriptThing&, const CCharString&) const { abort(); }
inline bool CGameScriptInterface::IsHeroNaked() const { abort(); }
inline void CGameScriptInterface::RemoveHeroClothing() const { abort(); }
inline void CGameScriptInterface::SetHeroAsWearing(const CCharString&) const { abort(); }
inline void CGameScriptInterface::ChangeHeroHairstyle(const CCharString&) const { abort(); }
inline void CGameScriptInterface::RemoveHeroHairstyle() const { abort(); }
inline bool CGameScriptInterface::IsWearingHairstyle(CScriptThing&, const CCharString&) const { abort(); }
inline bool CGameScriptInterface::IsPlayerCarryingItemOfType(const CCharString&) const { abort(); }
inline bool CGameScriptInterface::IsPlayerWieldingWeapon() const { abort(); }
inline bool CGameScriptInterface::IsEntityWieldingWeapon(const CScriptThing&) const { abort(); }
inline bool CGameScriptInterface::IsEntityWieldingMeleeWeapon(const CScriptThing&) const { abort(); }
inline bool CGameScriptInterface::IsEntityWieldingRangedWeapon(const CScriptThing&) const { abort(); }
inline bool CGameScriptInterface::GetPreviouslyWieldedMeleeWeaponName(CCharString&) const { abort(); }
inline bool CGameScriptInterface::GetPreviouslyWieldedRangedWeaponName(CCharString&) const { abort(); }
inline bool CGameScriptInterface::IsEntityAbleToAttack(const CScriptThing&) const { abort(); }
inline CScriptThing CGameScriptInterface::EntityGetThingInPrimarySlot(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::ApplyHeroPenaltyForDeath() const { abort(); }
inline void CGameScriptInterface::GiveHeroTitle(const CCharString&) const { abort(); }
inline EHeroTitle CGameScriptInterface::GetHeroTitle() const { abort(); }
inline void CGameScriptInterface::EntitySetAsMarryable(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntitySetAsAbleToRegionFollowWhenMarried(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntityForceMarriageToHero(const CScriptThing&, bool) const { abort(); }
inline bool CGameScriptInterface::IsEntityMarriedToHero(const CScriptThing&) const { abort(); }
inline bool CGameScriptInterface::IsEntityMarriable(const CScriptThing&) const { abort(); }
inline bool CGameScriptInterface::GetHeroHasMarried() const { abort(); }
inline bool CGameScriptInterface::GetHeroHasCurrentMarriage() const { abort(); }
inline bool CGameScriptInterface::GetHeroHasDivorcedMarriage() const { abort(); }
inline bool CGameScriptInterface::GetHeroHasChildren() const { abort(); }
inline bool CGameScriptInterface::GetHeroHasMurderedWife() const { abort(); }
inline bool CGameScriptInterface::IsHeroChild() const { abort(); }
inline void CGameScriptInterface::CancelHeroTeleportEffects() const { abort(); }
inline long CGameScriptInterface::GetNumberOfTimesHeroHasHadSex() const { abort(); }
inline void CGameScriptInterface::SetNumberOfTimesHeroHasHadSex(long) const { abort(); }
inline void CGameScriptInterface::SetHeroAsHavingHadSex(bool) const { abort(); }
inline void CGameScriptInterface::SetHeroAsHavingHadGaySex(bool) const { abort(); }
inline void CGameScriptInterface::GiveThingHeroRewardItem(const CScriptThing&, const CCharString&, const CCharString&) const { abort(); }
inline void CGameScriptInterface::GiveThingItemInHand(const CScriptThing&, const CCharString&, bool) const { abort(); }
inline void CGameScriptInterface::GiveThingItemInSlot(const CScriptThing&, const CCharString&, const CCharString&) const { abort(); }
inline void CGameScriptInterface::GiveHeroExpression(const CCharString&, long, bool) const { abort(); }
inline bool CGameScriptInterface::HeroHasExpression(const CCharString&) const { abort(); }
inline bool CGameScriptInterface::IsHeroPerformingExpression(const CCharString&) const { abort(); }
inline bool CGameScriptInterface::IsDPadButtonHeldForExpression(const CCharString&) const { abort(); }
inline void CGameScriptInterface::EntityFollowThing(const CScriptThing&, const CScriptThing&, float, bool) const { abort(); }
inline void CGameScriptInterface::EntityStopFollowing(const CScriptThing&) const { abort(); }
inline bool CGameScriptInterface::GetFollowingEntityList(const CScriptThing&, std::vector<CScriptThing,std::allocator<CScriptThing> >&) const { abort(); }
inline bool CGameScriptInterface::GetHeroSummonedCreaturesList(std::vector<CScriptThing,std::allocator<CScriptThing> >&) const { abort(); }
inline bool CGameScriptInterface::GetPerceivingHeroEntityList(std::vector<CScriptThing,std::allocator<CScriptThing> >&) const { abort(); }
inline bool CGameScriptInterface::IsEntityFollowingHero(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::EntitySetAsAllowedToFollowHero(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntitySetAsAllowedToChangeRegionFollowingState(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntitySetAsRespondingToFollowAndWaitExpressions(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntitySetAsMirroringHeroEnemyRelationsWhileFollowing(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::TeleportAllFollowersToHeroPosition() const { abort(); }
inline void CGameScriptInterface::EntityTeleportToHeroPosition(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::SendEntityEvent(NEntityEvents::EEventType, const CScriptThing&, const CScriptThing&, CThing*) const { abort(); }
inline float CGameScriptInterface::GetWaterHeightAtPosition(const C3DVector&) const { abort(); }
inline bool CGameScriptInterface::IsFishingSpotEnabled(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::DisableFishingSpot(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::UpdateFishWeight(const CScriptThing&) const { abort(); }
inline float CGameScriptInterface::GetBestFishWeight(const CCharString&) const { abort(); }
inline void CGameScriptInterface::HeroGoFishing(bool) const { abort(); }
inline long CGameScriptInterface::GetHeroFishingLevel() const { abort(); }
inline void CGameScriptInterface::HeroGoDigging() const { abort(); }
inline void CGameScriptInterface::HeroStopDigging() const { abort(); }
inline void CGameScriptInterface::HeroPlayOracleMinigame() const { abort(); }
inline bool CGameScriptInterface::IsHeroPlayingOracleMinigame() const { abort(); }
inline bool CGameScriptInterface::HasHeroWonOracleMinigame() const { abort(); }
inline void CGameScriptInterface::HeroPlayFireheartMinigame() const { abort(); }
inline void CGameScriptInterface::HeroQuitFireheartMinigame() const { abort(); }
inline bool CGameScriptInterface::HasHeroForceQuitFireheartMinigame() const { abort(); }
inline float CGameScriptInterface::GetHeroHealth() const { abort(); }
inline float CGameScriptInterface::GetHeroHealthMax() const { abort(); }
inline float CGameScriptInterface::GetHeroHealthPercentage() const { abort(); }
inline long CGameScriptInterface::GetHeroWillEnergy() const { abort(); }
inline long CGameScriptInterface::GetHeroWillEnergyMax() const { abort(); }
inline long CGameScriptInterface::GetHeroWillEnergyPercentage() const { abort(); }
inline void CGameScriptInterface::ChangeHeroHealthBy(float, bool, bool) const { abort(); }
inline float CGameScriptInterface::GetHealth(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::ModifyThingHealth(const CScriptThing&, float, bool) const { abort(); }
inline void CGameScriptInterface::EntitySetMaxHealth(const CScriptThing&, float, bool) const { abort(); }
inline void CGameScriptInterface::SetThingAsKilled(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::GiveHeroNewQuestObjective(const CCharString&, unsigned long) const { abort(); }
inline void CGameScriptInterface::TellHeroQuestObjectiveCompleted(unsigned long) const { abort(); }
inline void CGameScriptInterface::TellHeroQuestObjectiveFailed(unsigned long) const { abort(); }
inline void CGameScriptInterface::AddQuestRegion(const CCharString&, const CCharString&) const { abort(); }
inline void CGameScriptInterface::SetQuestWorldMapOffset(const CCharString&, const C2DCoordI&) const { abort(); }
inline bool CGameScriptInterface::IsHeroOnQuest() const { abort(); }
inline void CGameScriptInterface::HeroReceiveMessageFromGuildMaster(const CCharString&, const CCharString&, bool, bool) const { abort(); }
inline void CGameScriptInterface::SetGuildMasterMessages(bool) const { abort(); }
inline void CGameScriptInterface::ActivateQuest(const CCharString&) const { abort(); }
inline void CGameScriptInterface::ActivateMultipleQuests(const CArray<CCharString>&) const { abort(); }
inline void CGameScriptInterface::ActivateQuestWithoutLoadingResources(const CCharString&) const { abort(); }
inline void CGameScriptInterface::ActivateMultipleQuestsWithoutLoadingResources(const CArray<CCharString>&) const { abort(); }
inline void CGameScriptInterface::DeactivateQuest(const CCharString&, unsigned long) const { abort(); }
inline void CGameScriptInterface::DeactivateQuestLater(const CCharString&, unsigned long) const { abort(); }
inline void CGameScriptInterface::PrepareQuestsWhenFinalQuestIsActivated(const CCharString&) const { abort(); }
inline void CGameScriptInterface::PrepareQuestsWhenFinalQuestIsCompleted() const { abort(); }
inline bool CGameScriptInterface::IsQuestActive(const CCharString&) const { abort(); }
inline bool CGameScriptInterface::IsQuestRegistered(const CCharString&) const { abort(); }
inline bool CGameScriptInterface::IsQuestCompleted(const CCharString&) const { abort(); }
inline bool CGameScriptInterface::IsQuestFailed(const CCharString&) const { abort(); }
inline void CGameScriptInterface::SetQuestAsCompleted(const CCharString&, bool, bool, bool) const { abort(); }
inline void CGameScriptInterface::SetQuestAsFailed(const CCharString&, bool, const CWideString&, bool) const { abort(); }
inline void CGameScriptInterface::SetQuestAsPersistent(const CCharString&, bool) const { abort(); }
inline const CCharString& CGameScriptInterface::GetExclusiveQuestScriptName() const { abort(); }
inline void CGameScriptInterface::AddQuestCard(const CCharString&, const CCharString&, bool, bool) const { abort(); }
inline void CGameScriptInterface::RemoveQuestCardFromGuild(const CCharString&) const { abort(); }
inline void CGameScriptInterface::RemoveQuestCardFromHero(const CCharString&) const { abort(); }
inline void CGameScriptInterface::GiveHeroQuestCardDirectly(const CCharString&, const CCharString&, bool) const { abort(); }
inline void CGameScriptInterface::SetQuestCardObjective(const CCharString&, const CCharString&, const CCharString&, const CCharString&) const { abort(); }
inline void CGameScriptInterface::SetQuestCardGoldReward(const CCharString&, long) const { abort(); }
inline void CGameScriptInterface::SetQuestCardRenownReward(const CCharString&, long) const { abort(); }
inline void CGameScriptInterface::RemoveAllAvailableQuestCardsFromGuild() const { abort(); }
inline void CGameScriptInterface::FailAllActiveQuests() const { abort(); }
inline void CGameScriptInterface::GetAllActiveQuestInfo(std::vector<CCharString,std::allocator<CCharString> >&, std::vector<CCharString,std::allocator<CCharString> >&) const { abort(); }
inline void CGameScriptInterface::AddFeatCard(long, const CCharString&, const CCharString&) const { abort(); }
inline void CGameScriptInterface::AddBoast(const CCharString&, long, long, long, bool, const CCharString&, long) const { abort(); }
inline void CGameScriptInterface::RemoveBoast(long, const CCharString&) const { abort(); }
inline void CGameScriptInterface::SetBoastAsFailed(long, const CCharString&) const { abort(); }
inline void CGameScriptInterface::SetBoastAsCompleted(long, const CCharString&) const { abort(); }
inline bool CGameScriptInterface::IsBoastTaken(long, const CCharString&) const { abort(); }
inline void CGameScriptInterface::AddLogBookEntry(const CWideString&, const CWideString&, const CWideString&, long) const { abort(); }
inline void CGameScriptInterface::KickOffQuestStartScreen(const CCharString&, bool, bool) const { abort(); }
inline void CGameScriptInterface::KickOffDeathScreen() const { abort(); }
inline void CGameScriptInterface::KickOffCreditsScreen(CCharString&) const { abort(); }
inline void CGameScriptInterface::SetPreferredQuickAccessItem(const CCharString&, long, long) const { abort(); }
inline CCharString CGameScriptInterface::GetDeathRecoveryMarkerName() const { abort(); }
inline void CGameScriptInterface::SetDeathRecoveryMarkerName(const CCharString&) const { abort(); }
inline void CGameScriptInterface::ResetDeathRecoveryMarkerNameToDefault() const { abort(); }
inline bool CGameScriptInterface::IsToFailQuestOnDeath() const { abort(); }
inline void CGameScriptInterface::SetWhetherToFailQuestOnDeath(bool) const { abort(); }
inline void CGameScriptInterface::ResetWhetherToFailQuestOnDeathToDefault() const { abort(); }
inline CScriptThing CGameScriptInterface::GetMostRecentValidUsedTarget() const { abort(); }
inline CCharString CGameScriptInterface::GetMostRecentValidUsedTargetName() const { abort(); }
inline void CGameScriptInterface::DisplayQuestInfo(bool) const { abort(); }
inline void CGameScriptInterface::SetQuestInfoName(const char*) const { abort(); }
inline void CGameScriptInterface::SetQuestInfoText(const char*) const { abort(); }
inline long CGameScriptInterface::AddQuestInfoBar(float, float, const CRGBColour&, const CRGBColour&, const CCharString&, const CCharString&, float) const { abort(); }
inline long CGameScriptInterface::AddQuestInfoBarHealth(const CScriptThing&, const CRGBColour&, const CCharString&, float) const { abort(); }
inline long CGameScriptInterface::AddQuestInfoTimer(const CTimer&, const CCharString&, float) const { abort(); }
inline long CGameScriptInterface::AddQuestInfoCounter(const CCounter&, const CCharString&, float) const { abort(); }
inline long CGameScriptInterface::AddQuestInfoCounter(const CCharString&, long, float) const { abort(); }
inline long CGameScriptInterface::AddQuestInfoCounterList(const CCharString&, long, float) const { abort(); }
inline long CGameScriptInterface::AddQuestInfoTick(const CCharString&, bool, float) const { abort(); }
inline long CGameScriptInterface::AddQuestInfoTick(EGameAction, bool, float) const { abort(); }
inline void CGameScriptInterface::UpdateQuestInfoBar(long, float, float, float) const { abort(); }
inline void CGameScriptInterface::ChangeQuestInfoBarColour(long, const CRGBColour&, const CRGBColour&) const { abort(); }
inline void CGameScriptInterface::UpdateQuestInfoTimer(long, float) const { abort(); }
inline void CGameScriptInterface::UpdateQuestInfoCounter(long, long, long) const { abort(); }
inline void CGameScriptInterface::UpdateQuestInfoCounterList(long, long, long) const { abort(); }
inline void CGameScriptInterface::UpdateQuestInfoTick(long, bool) const { abort(); }
inline void CGameScriptInterface::RemoveQuestInfoElement(long) const { abort(); }
inline void CGameScriptInterface::RemoveAllQuestInfoElements() const { abort(); }
inline void CGameScriptInterface::DisplayTime(bool) const { abort(); }
inline void CGameScriptInterface::DisplayMoneyBag(bool) const { abort(); }
inline void CGameScriptInterface::DisplayMiniGameInfo(bool, EMiniGameType) const { abort(); }
inline void CGameScriptInterface::UpdateMiniGameInfoBar(float) const { abort(); }
inline bool CGameScriptInterface::IsEntityPickPocketable(const CScriptThing&) const { abort(); }
inline bool CGameScriptInterface::IsEntityPickLockable(const CScriptThing&) const { abort(); }
inline bool CGameScriptInterface::IsEntityStealable(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::EntitySetAsPickPocketed(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::EntitySetAsPickLocked(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::EntitySetAsStolen(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::MiniMapAddMarker(const CScriptThing&, const CCharString&) const { abort(); }
inline void CGameScriptInterface::MiniMapSetMarkerGraphic(const CScriptThing&, const CCharString&) const { abort(); }
inline void CGameScriptInterface::MiniMapRemoveMarker(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::MiniMapRemoveAllMarkers() const { abort(); }
inline void CGameScriptInterface::MiniMapAllowRouteBetweenRegions(const CCharString&, const CCharString&, bool) const { abort(); }
inline void CGameScriptInterface::MiniMapSetAsEnabled(bool) const { abort(); }
inline void CGameScriptInterface::EntitySetAsHiddenOnMiniMap(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::SetHUDEnabled(bool) const { abort(); }
inline bool CGameScriptInterface::TextEntryExists(const CCharString&) const { abort(); }
inline CCharString CGameScriptInterface::GetValidTextEntryNameWithAttitude(const CScriptThing&, const CCharString&) const { abort(); }
inline void CGameScriptInterface::SetThingHasInformation(const CScriptThing&, bool, bool, bool) const { abort(); }
inline void CGameScriptInterface::ClearThingHasInformation(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::EntitySetWillBeUsingNarrator(const CScriptThing&, const CCharString&) const { abort(); }
inline void CGameScriptInterface::EntityResetAsPureAINarrator(const CScriptThing&) const { abort(); }
inline long CGameScriptInterface::AddNewConversation(const CScriptThing&, bool, bool) const { abort(); }
inline void CGameScriptInterface::AddPersonToConversation(long, const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::AddLineToConversation(long, const CCharString&, bool, const CScriptThing&, const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::RemoveConversation(long, bool) const { abort(); }
inline bool CGameScriptInterface::IsConversationActive(long) const { abort(); }
inline void CGameScriptInterface::PlayAVIMovie(const CCharString&) const { abort(); }
inline void CGameScriptInterface::StartMovieSequence(const CCharString&, CScriptGameResourceObjectMovieBase&) { abort(); }
inline void CGameScriptInterface::FixMovieSequenceCamera(bool) const { abort(); }
inline void CGameScriptInterface::FadeScreenOutUntilNextCallToFadeScreenIn(float, float) { abort(); }
inline bool CGameScriptInterface::FadeScreenOut(float, float, CRGBColour) { abort(); }
inline void CGameScriptInterface::FadeScreenIn() { abort(); }
inline bool CGameScriptInterface::IsScreenFadingOut() const { abort(); }
inline void CGameScriptInterface::Pause(float) const { abort(); }
inline void CGameScriptInterface::EndCutFade() { abort(); }
inline void CGameScriptInterface::EndLetterBox() { abort(); }
inline void CGameScriptInterface::PauseAllNonScriptedEntities(bool) { abort(); }
inline void CGameScriptInterface::PauseAllEntities(bool) { abort(); }
inline void CGameScriptInterface::SetAllowScreenFadingOnNextRegionChange(bool) { abort(); }
inline void CGameScriptInterface::SetAllowScreenFadingIfAlreadyFaded(bool) { abort(); }
inline void CGameScriptInterface::SetToKeepHeroAbilitiesDuringCutscenes(bool) const { abort(); }
inline void CGameScriptInterface::SetToDisplayTutorialsDuringCutscenes(bool) const { abort(); }
inline void CGameScriptInterface::SetCutsceneMode(bool, bool) const { abort(); }
inline bool CGameScriptInterface::IsInCutscene() const { abort(); }
inline void CGameScriptInterface::SetCutsceneSkippable(bool) const { abort(); }
inline void CGameScriptInterface::SetCutsceneSkippableWhilePaused(bool) const { abort(); }
inline void CGameScriptInterface::SetCutsceneActionMode(bool, const CCharString&) const { abort(); }
inline void CGameScriptInterface::PreloadNewScene(float) const { abort(); }
inline void CGameScriptInterface::StartProgressDisplay() const { abort(); }
inline void CGameScriptInterface::StopProgressDisplay() const { abort(); }
inline void CGameScriptInterface::SetScreenMessagesEnabled(bool) const { abort(); }
inline bool CGameScriptInterface::IsHeroControlledByPlayer() const { abort(); }
inline bool CGameScriptInterface::IsInMovieSequence() const { abort(); }
inline void CGameScriptInterface::CancelAbilitiesForCutscene() const { abort(); }
inline void CGameScriptInterface::ResumeAbilitiesForCutscene() const { abort(); }
inline void CGameScriptInterface::CancelUsingAbility(EHeroAbility) const { abort(); }
inline void CGameScriptInterface::SetAbilityAvailability(EHeroAbility, bool) const { abort(); }
inline void CGameScriptInterface::SetEnvironmentalEffectsAlwaysUpdate(bool) const { abort(); }
inline void CGameScriptInterface::SetDeadCreaturesAndExperienceOrbsAndDropBagsAsHidden(bool) const { abort(); }
inline void CGameScriptInterface::RemoveDeadCreature(const CCharString&) const { abort(); }
inline void CGameScriptInterface::CameraSetCameraPreloadFlag(bool) const { abort(); }
inline void CGameScriptInterface::CameraCircleAroundThing(const CScriptThing&, const C3DVector&, float) const { abort(); }
inline void CGameScriptInterface::CameraCircleAroundPos(const C3DVector&, const C3DVector&, float) const { abort(); }
inline void CGameScriptInterface::CameraMoveToPosAndLookAtPos(const C3DVector&, const C3DVector&, float) const { abort(); }
inline void CGameScriptInterface::CameraMoveToPosAndLookAtThing(const C3DVector&, const CScriptThing&, float) const { abort(); }
inline void CGameScriptInterface::CameraMoveBetweenLookingAt(const C3DVector&, const C3DVector&, const C3DVector&, float, float) const { abort(); }
inline void CGameScriptInterface::CameraMoveBetweenLookingAt(const C3DVector&, const C3DVector&, const CScriptThing&, float, float) const { abort(); }
inline void CGameScriptInterface::CameraMoveBetweenLookFromAndLookTo(const C3DVector&, const C3DVector&, const C3DVector&, const C3DVector&, float) const { abort(); }
inline void CGameScriptInterface::CameraUseCameraPoint(const CCharString&, const CScriptThing&, float, long, long) const { abort(); }
inline void CGameScriptInterface::CameraUseCameraPoint(const CScriptThing&, const CScriptThing&, float, long, long) const { abort(); }
inline void CGameScriptInterface::CameraUseCameraPoint(const CCharString&, const C3DVector*, const CRightHandedSet*, float, long, long) const { abort(); }
inline void CGameScriptInterface::CameraUseCameraPoint(const CScriptThing&, const C3DVector*, const CRightHandedSet*, float, long, long) const { abort(); }
inline void CGameScriptInterface::CameraDoConversation(const CScriptThing&, const CScriptThing&, ECameraOp, bool) const { abort(); }
inline void CGameScriptInterface::CameraDefault() { abort(); }
inline void CGameScriptInterface::CameraResetToViewBehindHero(float) { abort(); }
inline bool CGameScriptInterface::IsCameraInScriptedMode() const { abort(); }
inline void CGameScriptInterface::CameraUseScreenEffect(float, float, float) const { abort(); }
inline void CGameScriptInterface::CameraCancelScreenEffect() const { abort(); }
inline bool CGameScriptInterface::IsCameraPosOnScreen(const C3DVector&) const { abort(); }
inline float CGameScriptInterface::GetGameAngleXY() const { abort(); }
inline void CGameScriptInterface::CameraEarthquakeIntensityAtPos(const C3DVector&, float, float) const { abort(); }
inline void CGameScriptInterface::CameraShake(float, float) const { abort(); }
inline void CGameScriptInterface::OpenDoor(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::CloseDoor(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::OpenHouseDoors(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::CloseHouseDoors(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::JamDoor(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::SetDoorTriggerType(const CScriptThing&, EDoorTriggerType) const { abort(); }
inline void CGameScriptInterface::OverrideAutomaticHouseLocking(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::SetHouseOwnedByPlayer(const CScriptThing&, bool, bool) const { abort(); }
inline void CGameScriptInterface::SetBuyableHouseAsScripted(const CScriptThing&, bool) const { abort(); }
inline bool CGameScriptInterface::IsChestOpen(const CScriptThing&) const { abort(); }
inline bool CGameScriptInterface::OpenChest(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::CloseChest(const CScriptThing&) const { abort(); }
inline long CGameScriptInterface::GetNumberOfKeysNeededToUnlockChest(const CScriptThing&, CCharString&) const { abort(); }
inline void CGameScriptInterface::DisplayLockedChestMessage(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::SetTrophyAsMountable(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::SetVillageLimbo(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::SetCreatureNotReload(const CScriptThing&) const { abort(); }
inline bool CGameScriptInterface::IsSleepingTime(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::EnableGuards(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EnableVillagerDefTypes(const CScriptThing&, bool, const CCharString&) const { abort(); }
inline CScriptThing CGameScriptInterface::TryToRespawnDefNamed(const CScriptThing&, const CCharString&, const C3DVector&) const { abort(); }
inline void CGameScriptInterface::ClearHeroEnemyOfGuards(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::SetThingAsUsable(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::SetThingHomeBuilding(const CScriptThing&, const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::SetVillageAttitude(const CScriptThing&, EScriptVillageAttitude) const { abort(); }
inline void CGameScriptInterface::AddCrimeCommitted(const CScriptThing&, ECrime, bool, const CScriptThing*, const CScriptThing*, EOpinionPostDeedType) const { abort(); }
inline void CGameScriptInterface::GiveThingBestEnemyTarget(const CScriptThing&, const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::ClearThingBestEnemyTarget(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::EntitySetInLimbo(const CScriptThing&, bool, bool) const { abort(); }
inline bool CGameScriptInterface::IsEntityInLimbo(const CScriptThing&) const { abort(); }
inline bool CGameScriptInterface::EntityGetShotStrikePos(const CScriptThing&, C3DVector&) const { abort(); }
inline void CGameScriptInterface::EntitySetNegateAllHits(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntitySetEvadeAllHits(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntitySetAbleToBeEngagedInCombat(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntitySetAlwaysBlockAttacksFromThing(const CScriptThing&, const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntitySetAttackThingImmediately(const CScriptThing&, const CScriptThing&, bool, bool) const { abort(); }
inline void CGameScriptInterface::EntitySetCombatType(const CScriptThing&, const CCharString&) const { abort(); }
inline void CGameScriptInterface::EntityResetCombatTypeToDefault(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::EntitySetMaxNumberOfAttackers(const CScriptThing&, long) const { abort(); }
inline void CGameScriptInterface::EntityClearMaxNumberOfAttackers(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::EntityAttachToScript(const CScriptThing&, const CCharString&) const { abort(); }
inline void CGameScriptInterface::EntitySetCombatAbility(const CScriptThing&, float) const { abort(); }
inline void CGameScriptInterface::EntitySetRangedTarget(const CScriptThing&, const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::EntityClearRangedTarget(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::EntitySetTargetable(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntitySetTargetingType(const CScriptThing&, ETargetingType) const { abort(); }
inline void CGameScriptInterface::EntitySetTargetingValidTargetWithoutLOS(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntityTeleportToThing(const CScriptThing&, const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntityTeleportToPosition(const CScriptThing&, const C3DVector&, float, bool, bool) const { abort(); }
inline void CGameScriptInterface::EntitySetFacingAngle(const CScriptThing&, float, bool) const { abort(); }
inline void CGameScriptInterface::EntitySetFacingAngleTowardsThing(const CScriptThing&, const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntitySetPerceptionVariables(const CScriptThing&, float, float, float) const { abort(); }
inline void CGameScriptInterface::SetThingPersistent(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntitySetThingAsWantingMoney(const CScriptThing&, long) const { abort(); }
inline void CGameScriptInterface::EntitySetAppearanceMorphSeed(const CScriptThing&, long) const { abort(); }
inline void CGameScriptInterface::SetEntityAsRegionFollowing(const CScriptThing&, const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::SetEntityAsFollowingHeroThroughTeleporters(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntitySetAppearanceSeed(const CScriptThing&, unsigned long) const { abort(); }
inline void CGameScriptInterface::EntityGetAppearanceSeed(const CScriptThing&, unsigned long&) const { abort(); }
inline void CGameScriptInterface::EntitySetAsForSale(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntitySetStockItemPrice(const CScriptThing&, long) const { abort(); }
inline long CGameScriptInterface::EntityGetStockItemPrice(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::EntityPlayObjectAnimation(const CScriptThing&, const CCharString&, bool) const { abort(); }
inline void CGameScriptInterface::EntitySetMaxRunningSpeed(const CScriptThing&, float) const { abort(); }
inline void CGameScriptInterface::EntitySetMaxWalkingSpeed(const CScriptThing&, float) const { abort(); }
inline void CGameScriptInterface::EntityResetMaxRunningSpeed(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::EntityResetMaxWalkingSpeed(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::EntityAttachToVillage(const CScriptThing&, const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::EntitySetAsSittingOnFloor(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntitySetAsHavingBoundHands(CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntitySetAsRemoveAllMovementBlockingModes(CScriptThing&) const { abort(); }
inline void CGameScriptInterface::EntitySetAsScared(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntitySetAsDrunk(CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntityForceToLookAtThing(const CScriptThing&, const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::EntityForceToLookAtCamera(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntityForceToLookAtNothing(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::EntityResetForceToLookAt(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::EntitySetShotAccuracyPercentage(const CScriptThing&, long) const { abort(); }
inline CScriptThing CGameScriptInterface::EntityGetStandingOnThing(const CScriptThing&) const { abort(); }
inline CScriptThing CGameScriptInterface::EntityGetStandingInsideBuilding(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::EntityDropGenericBox(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::EntitySheatheWeapons(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntityUnsheatheWeapons(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntityUnsheatheMeleeWeapon(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntityUnsheatheRangedWeapon(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntitySetAlpha(const CScriptThing&, float, bool) const { abort(); }
inline void CGameScriptInterface::EntitySetAsDrawable(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntitySetCutsceneBehaviour(const CScriptThing&, ECutsceneBehaviour) const { abort(); }
inline ESex CGameScriptInterface::EntityGetSex(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::EntitySetAsAbleToWalkThroughSolidObjects(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntitySetAsRespondToHit(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntitySetAsDamageable(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntitySetAsKillable(const CScriptThing&, bool, bool) const { abort(); }
inline void CGameScriptInterface::EntitySetAsLocked(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntityDecapitate(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::EntityGiveGold(const CScriptThing&, long) const { abort(); }
inline void CGameScriptInterface::EntitySetAllowBossPhaseChanges(const CScriptThing&, bool) const { abort(); }
inline long CGameScriptInterface::EntityGetBossPhase(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::EntitySetBossPhase(const CScriptThing&, long) const { abort(); }
inline void CGameScriptInterface::EntityResetCreatureMode(const CScriptThing&) const { abort(); }
inline bool CGameScriptInterface::EntitySetAsReceivingEvents(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntitySetAsToAddToComboMultiplierWhenHit(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntitySetAsToAddToStatChangesWhenHit(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntityLeaveCombatStance(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::EntitySetAsUseMovementInActions(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntitySetAsDisplayingEmoteIcon(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntitySetAsCollidableToThings(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntityEnableGravity(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntitySetLightAsOn(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntityFadeOut(const CScriptThing&, float) const { abort(); }
inline void CGameScriptInterface::EntityFadeIn(const CScriptThing&, float) const { abort(); }
inline void CGameScriptInterface::EntityBeginLoadingAnimation(const CScriptThing&, const CCharString&) const { abort(); }
inline void CGameScriptInterface::EntityBeginLoadingBasicAnimations(const CScriptThing&) const { abort(); }
inline bool CGameScriptInterface::EntityCastForcePush(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntityCastLightningAtTarget(const CScriptThing&, const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::BeginLoadingMesh(const CCharString&) const { abort(); }
inline bool CGameScriptInterface::EntityWillTeleportToArea(const CScriptThing&, C3DVector, float, float) const { abort(); }
inline void CGameScriptInterface::EntityStartScreamerSuperAttackThing(const CScriptThing&, const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::EntityEndScreamerSuperAttackThing(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::SetHeroGuideToShowQuestCardsWhenSpokenTo(bool) { abort(); }
inline void CGameScriptInterface::SetLightColour(const CScriptThing&, const CRGBColour&) const { abort(); }
inline void CGameScriptInterface::CreatureGeneratorSetFamily(const CScriptThing&, const CCharString&) const { abort(); }
inline void CGameScriptInterface::CreatureGeneratorTrigger(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::CreatureGeneratorSetAlwaysCreateCreaturesOnTrigger(const CScriptThing&, bool) const { abort(); }
inline bool CGameScriptInterface::CreatureGeneratorIsDepleted(const CScriptThing&) const { abort(); }
inline bool CGameScriptInterface::CreatureGeneratorIsDestroyed(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::CreatureGeneratorSetGeneratedCreatureScriptName(const CScriptThing&, const CCharString&) const { abort(); }
inline void CGameScriptInterface::CreatureGeneratorSetNumTriggers(const CScriptThing&, long) const { abort(); }
inline long CGameScriptInterface::CreatureGeneratorGetNumGeneratedCreatures(const CScriptThing&) const { abort(); }
inline bool CGameScriptInterface::CreatureGeneratorAreAllCreaturesAlive(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::CreatureGeneratorAddTriggerer(const CScriptThing&, const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::CreatureGeneratorRemoveTriggerer(const CScriptThing&, const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::SetCreatureGeneratorEnabled(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::SetCreatureGeneratorsEnabled(const CCharString&, bool) const { abort(); }
inline void CGameScriptInterface::SetCreatureGeneratorsEnabledDuringScript(const CCharString&, bool) const { abort(); }
inline void CGameScriptInterface::SetCreatureGeneratorsCreatureGroupAsEnabled(ECreatureGroup, bool) const { abort(); }
inline bool CGameScriptInterface::IsCreatureGenerationEnabledForRegion(const CCharString&) const { abort(); }
inline bool CGameScriptInterface::IsCreatureFlying(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::SetTeleporterAsActive(const CScriptThing&, bool) const { abort(); }
inline bool CGameScriptInterface::IsTeleporterActive(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::SetTeleportingAsActive(bool) const { abort(); }
inline bool CGameScriptInterface::IsTeleportingActive() const { abort(); }
inline void CGameScriptInterface::SetRegionExitAsActive(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::SetRegionEntranceAsActive(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::SetRegionTextDisplayAsActive(bool) const { abort(); }
inline void CGameScriptInterface::SetHeroSleepingAsEnabled(bool) const { abort(); }
inline bool CGameScriptInterface::IsHeroSleepingEnabled() const { abort(); }
inline void CGameScriptInterface::SetExperienceSpendingAsEnabled(bool) const { abort(); }
inline void CGameScriptInterface::SetMoralityChangingAsEnabled(bool) const { abort(); }
inline void CGameScriptInterface::SetSummonerDeathExplosionAffectsHero(bool) const { abort(); }
inline CScriptThing CGameScriptInterface::GetNearestEnabledDiggingSpot(const CScriptThing&) const { abort(); }
inline bool CGameScriptInterface::IsDiggingSpotEnabled(const CScriptThing&) const { abort(); }
inline bool CGameScriptInterface::IsDiggingSpotHidden(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::SetDiggingSpotAsHidden(const CScriptThing&, bool) const { abort(); }
inline bool CGameScriptInterface::CheckForCameraMessage(const CCharString&) const { abort(); }
inline void CGameScriptInterface::WaitForCameraMessage(const CCharString&) const { abort(); }
inline void CGameScriptInterface::SetThingAsConscious(const CScriptThing&, bool, const CCharString&) const { abort(); }
inline void CGameScriptInterface::SetFireToThing(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::ExtinguishFiresOnThing(const CScriptThing&) const { abort(); }
inline bool CGameScriptInterface::IsThingOnFire(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::AddItemToContainer(const CScriptThing&, const CCharString&) const { abort(); }
inline void CGameScriptInterface::RemoveItemFromContainer(const CScriptThing&, const CCharString&) const { abort(); }
inline void CGameScriptInterface::EntitySetDeathContainerAsEnabled(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::GetItemDefNamesFromContainer(const CScriptThing&, std::vector<CCharString,std::allocator<CCharString> >&) const { abort(); }
inline void CGameScriptInterface::SetCreatureBrain(const CScriptThing&, const CCharString&) const { abort(); }
inline void CGameScriptInterface::EntitySetStategroupEnabled(const CScriptThing&, const CCharString&, bool) const { abort(); }
inline void CGameScriptInterface::EntitySetAllStategroupsEnabled(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntitySetCombatEnabled(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntitySetSleepEnabled(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntitySetOpinionReactionsEnabled(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntitySetDeedReactionsEnabled(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::DebugGetAllTextEntriesForTargetedThing(std::set<unsigned long,std::less<unsigned long>,std::allocator<unsigned long> >&) const { abort(); }
inline void CGameScriptInterface::EntitySetThingAsEnemyOfThing(const CScriptThing&, const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::EntityUnsetThingAsEnemyOfThing(const CScriptThing&, const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::EntitySetThingAsAllyOfThing(const CScriptThing&, const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::EntityUnsetThingAsAllyOfThing(const CScriptThing&, const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::EntitySetInFaction(const CScriptThing&, const CCharString&) const { abort(); }
inline void CGameScriptInterface::SetFactionAsAlliedToFaction(const CCharString&, const CCharString&) const { abort(); }
inline void CGameScriptInterface::SetFactionAsNeutralToFaction(const CCharString&, const CCharString&) const { abort(); }
inline void CGameScriptInterface::SetFactionAsEnemyToFaction(const CCharString&, const CCharString&) const { abort(); }
inline bool CGameScriptInterface::AreEntitiesEnemies(const CScriptThing&, const CScriptThing&) const { abort(); }
inline EOpinionAttitudeType CGameScriptInterface::GetNextInOpinionAttitudeGraph(EOpinionAttitudeType) const { abort(); }
inline void CGameScriptInterface::GetOpinionAttitudeAsString(EOpinionAttitudeType, CCharString&) const { abort(); }
inline EOpinionAttitudeType CGameScriptInterface::EntityGetOpinionAttitudeToPlayer(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::EntityGetOpinionAttitudeToPlayerAsString(const CScriptThing&, CCharString&) const { abort(); }
inline float CGameScriptInterface::EntityGetOpinionOfPlayer(const CScriptThing&, EOpinion) const { abort(); }
inline void CGameScriptInterface::EntitySetOpinionReactionMask(const CScriptThing&, long) const { abort(); }
inline void CGameScriptInterface::EntitySetOpinionReactionMask(const CScriptThing&, const CCharString&) const { abort(); }
inline void CGameScriptInterface::EntitySetOpinionDeedMask(const CScriptThing&, long) const { abort(); }
inline void CGameScriptInterface::EntitySetOpinionDeedMask(const CScriptThing&, const CCharString&) const { abort(); }
inline void CGameScriptInterface::EntitySetOpinionDeedTypeEnabled(const CScriptThing&, EOpinionDeedType, bool) const { abort(); }
inline void CGameScriptInterface::EntitySetOpinionAttitudeEnabled(const CScriptThing&, EOpinionAttitudeType, bool) const { abort(); }
inline void CGameScriptInterface::EntitySetOpinionReactionEnabled(const CScriptThing&, EOpinionReactionType, bool) const { abort(); }
inline void CGameScriptInterface::EntitySetPersonalityOverride(const CScriptThing&, const CCharString&) const { abort(); }
inline void CGameScriptInterface::EntitySetPersonalityOverride(const CScriptThing&, long) const { abort(); }
inline void CGameScriptInterface::EntityClearPersonalityOverride(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::EntitySetAsOpinionSource(const CScriptThing&, const CCharString&) const { abort(); }
inline void CGameScriptInterface::EntitySetAsOpinionSource(const CScriptThing&, long) const { abort(); }
inline void CGameScriptInterface::EntityUnsetAsOpinionSource(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::OpinionSourceSetAsExclusive(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::OpinionSourceSetAsAttentionGrabbing(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::EntityPostOpinionDeedToAll(const CScriptThing&, EOpinionDeedType) const { abort(); }
inline void CGameScriptInterface::EntityPostOpinionDeedToRecipient(const CScriptThing&, EOpinionDeedType, const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::EntityPostOpinionDeedToRecipientVillage(const CScriptThing&, EOpinionDeedType, const CScriptThing&) const { abort(); }
inline long CGameScriptInterface::EntityPostOpinionDeedKeepSearchingForWitnesses(const CScriptThing&, EOpinionDeedType, const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::RemoveOpinionDeedStillSearchingForWitnesses(const CScriptThing&, long) const { abort(); }
inline bool CGameScriptInterface::IsDeedWitnessed(long) const { abort(); }
inline bool CGameScriptInterface::CanThingBe_Seen_ByOtherThing(const CScriptThing&, const CScriptThing&) const { abort(); }
inline bool CGameScriptInterface::CanThingBe_NearlySeen_ByOtherThing(const CScriptThing&, const CScriptThing&) const { abort(); }
inline bool CGameScriptInterface::CanThingBe_Smelled_ByOtherThing(const CScriptThing&, const CScriptThing&) const { abort(); }
inline bool CGameScriptInterface::CanThingBe_Heard_ByOtherThing(const CScriptThing&, const CScriptThing&) const { abort(); }

inline void CGameScriptInterface::EntitySetAsAwareOfThing(const CScriptThing&, const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::EntitySetSoundRadius(const CScriptThing&, float) const { abort(); }
inline void CGameScriptInterface::EntitySetSmellRadius(const CScriptThing&, float) const { abort(); }
inline void CGameScriptInterface::EntitySetSightRadius(const CScriptThing&, float) const { abort(); }
inline void CGameScriptInterface::EntitySetExtendedSightRadius(const CScriptThing&, float) const { abort(); }
inline void CGameScriptInterface::EntitySetGiveUpChaseRadius(const CScriptThing&, float) const { abort(); }
inline float CGameScriptInterface::EntityGetHearingRadius(const CScriptThing&) const { abort(); }
inline bool CGameScriptInterface::ManuallyTriggerTrap(const CScriptThing&) const { abort(); }
inline bool CGameScriptInterface::ManuallyResetTrap(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::SetTimeOfDay(float) const { abort(); }
inline long CGameScriptInterface::GetTimeOfDay() const { abort(); }
inline void CGameScriptInterface::SetTimeAsStopped(bool, long&) const { abort(); }
inline void CGameScriptInterface::FastForwardTimeTo(float, float) const { abort(); }
inline bool CGameScriptInterface::IsTimeOfDayBetween(long, long) const { abort(); }
inline long CGameScriptInterface::GetDayOfWeek() const { abort(); }
inline long CGameScriptInterface::GetDayCount() const { abort(); }
inline long CGameScriptInterface::GetWorldFrame() const { abort(); }
inline long CGameScriptInterface::GetConstantFPS() const { abort(); }
inline CCharString CGameScriptInterface::GetActiveQuestName() const { abort(); }
inline void CGameScriptInterface::TransitionToTheme(const CCharString&, float) const { abort(); }
inline void CGameScriptInterface::ResetToDefaultTheme(float) const { abort(); }
inline void CGameScriptInterface::TransitionToThemeAllInternals(const CCharString&, float) const { abort(); }
inline void CGameScriptInterface::ResetToDefaultThemeAllInternals(float) const { abort(); }
inline void CGameScriptInterface::TransitionToThemeExternals(const CCharString&, float) const { abort(); }
inline void CGameScriptInterface::ResetToDefaultThemeExternals(float) const { abort(); }
inline void CGameScriptInterface::SetEnvironmentThemeWeightAllChannels(const CCharString&, float) const { abort(); }
inline void CGameScriptInterface::SetEnvironmentThemeWeightAllInternals(const CCharString&, float) const { abort(); }
inline void CGameScriptInterface::SetEnvironmentThemeWeightExternals(const CCharString&, float) const { abort(); }
inline void CGameScriptInterface::SetSoundThemesAsEnabledForRegion(const CCharString&, bool) const { abort(); }
inline void CGameScriptInterface::SetAllSoundsAsMuted(bool) const { abort(); }
inline void* CGameScriptInterface::RadialBlurFadeTo(float, C3DVector, float, C3DVector, float, float, float) const { abort(); }
inline void* CGameScriptInterface::RadialBlurFadeTo(float, float, float, float, float, float, float) const { abort(); }
inline void CGameScriptInterface::RadialBlurFadeOut(float, void*) const { abort(); }
inline bool CGameScriptInterface::IsRadialBlurFadeActive() const { abort(); }
inline void CGameScriptInterface::CancelRadialBlurFade() const { abort(); }
inline void CGameScriptInterface::RadialBlurSetCenterWorldPos(void*, const C3DVector&) const { abort(); }
inline void* CGameScriptInterface::DisplacementMonochromeEffectColourFadeTo(float, const CRGBFloatColour&) const { abort(); }
inline void CGameScriptInterface::DisplacementMonochromeEffectColourFadeOut(float, void*) const { abort(); }
inline void* CGameScriptInterface::ScreenFilterFadeTo(float, float, float, float, float, const CRGBFloatColour&, const std::vector<CScreenFilterSThingByPass,std::allocator<CScreenFilterSThingByPass> >&) const { abort(); }
inline void CGameScriptInterface::ScreenFilterFadeOut(float, void*) const { abort(); }
inline void CGameScriptInterface::SetThingAndCarriedItemsNotAffectedByScreenFilter(CScriptThing&, void*) const { abort(); }
inline void CGameScriptInterface::UnSetThingAndCarriedItemsNotAffectedByScreenFilter(CScriptThing&) const { abort(); }
inline bool CGameScriptInterface::IsGiftRomantic(const CCharString&) const { abort(); }
inline bool CGameScriptInterface::IsGiftFriendly(const CCharString&) const { abort(); }
inline bool CGameScriptInterface::IsGiftOffensive(const CCharString&) const { abort(); }
inline bool CGameScriptInterface::IsThingABed(const CScriptThing&) const { abort(); }
inline bool CGameScriptInterface::IsThingAChest(const CScriptThing&) const { abort(); }
inline bool CGameScriptInterface::IsThingADoor(const CScriptThing&) const { abort(); }
inline bool CGameScriptInterface::IsThingSmashable(const CScriptThing&) const { abort(); }
inline bool CGameScriptInterface::IsThingSearchable(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::ApplyScriptBrush(const CCharString&) const { abort(); }
inline void CGameScriptInterface::EnableDecals(bool) const { abort(); }
inline unsigned long CGameScriptInterface::PlayCriteriaSoundOnThing(const CScriptThing&, const CCharString&) const { abort(); }
inline unsigned long CGameScriptInterface::PlaySoundOnThing(const CScriptThing&, const CCharString&) const { abort(); }
inline unsigned long CGameScriptInterface::PlaySoundAtPos(const C3DVector&, const CCharString&) const { abort(); }
inline unsigned long CGameScriptInterface::Play2DSound(const CCharString&) const { abort(); }
inline bool CGameScriptInterface::IsSoundPlaying(unsigned long) const { abort(); }
inline void CGameScriptInterface::EnableSounds(bool) const { abort(); }
inline void CGameScriptInterface::StopSound(unsigned long) const { abort(); }
inline void CGameScriptInterface::OverrideMusic(EMusicSetType, bool, bool) const { abort(); }
inline void CGameScriptInterface::StopOverrideMusic(bool) const { abort(); }
inline void CGameScriptInterface::CacheMusicSet(EMusicSetType) const { abort(); }
inline void CGameScriptInterface::EnableDangerMusic(bool) const { abort(); }
inline bool CGameScriptInterface::IsDangerMusicEnabled() const { abort(); }
inline void CGameScriptInterface::StartCountdownTimer(float) const { abort(); }
inline float CGameScriptInterface::GetCountdownTimer() const { abort(); }
inline void CGameScriptInterface::AutoSaveCheckPoint() const { abort(); }
inline void CGameScriptInterface::AutoSaveQuestStart() const { abort(); }
inline void CGameScriptInterface::AutoSave() const { abort(); }
inline void CGameScriptInterface::SetSavingAsEnabled(bool) const { abort(); }
inline bool CGameScriptInterface::IsSavingEnabled() const { abort(); }
inline void CGameScriptInterface::SetSaveGameMarkerPos(const C3DVector&) const { abort(); }
inline void CGameScriptInterface::ResetToFrontEnd() const { abort(); }
inline void CGameScriptInterface::SetGuildSealRecallLocation(const C3DVector&, float) const { abort(); }
inline C3DVector CGameScriptInterface::GetGuildSealRecallPos() const { abort(); }
inline float CGameScriptInterface::GetGuildSealRecallAngleXY() const { abort(); }
inline void CGameScriptInterface::SetReadableObjectText(const CScriptThing&, const CWideString&) const { abort(); }
inline void CGameScriptInterface::SetReadableObjectTextTag(const CScriptThing&, const CCharString&) const { abort(); }
inline CWideString CGameScriptInterface::GetFormattedString(const CCharString&, const std::vector<CWideString,std::allocator<CWideString> >&) const { abort(); }
inline CWideString CGameScriptInterface::GetTextString(const CCharString&) const { abort(); }
inline void CGameScriptInterface::AddRumourCategory(const CCharString&) const { abort(); }
inline void CGameScriptInterface::AddNewRumourToCategory(const CCharString&, const CCharString&) const { abort(); }
inline void CGameScriptInterface::RemoveRumourCategory(const CCharString&) const { abort(); }
inline void CGameScriptInterface::SetCategoryActivity(const CCharString&, bool) const { abort(); }
inline void CGameScriptInterface::AddGossipVillage(const CCharString&, const CCharString&) const { abort(); }
inline void CGameScriptInterface::AddGossipFactionToCategory(const CCharString&, const CCharString&) const { abort(); }
inline void CGameScriptInterface::SetIsGossipForPlayer(const CCharString&, bool) const { abort(); }
inline void CGameScriptInterface::SetIsGossipForPlayer(CCharString, bool) { abort(); }
inline void CGameScriptInterface::UpdateOnlineScore_Archery(float) const { abort(); }
inline void CGameScriptInterface::UpdateOnlineScore_ChickenKick(float) const { abort(); }
inline void CGameScriptInterface::UpdateOnlineScore_ChapelOrTemple(float) const { abort(); }
inline void CGameScriptInterface::UpdateOnlineScore_FishingCompo(float) const { abort(); }
inline void CGameScriptInterface::UpdateScore_FishingCompetition(float) const { abort(); }
inline float CGameScriptInterface::GetBestTimePairs() const { abort(); }
inline float CGameScriptInterface::GetBestTimeSorting() const { abort(); }
inline long CGameScriptInterface::GetBestScoreBlackjack() const { abort(); }
inline long CGameScriptInterface::GetBestScoreCoinGolfOakVale() const { abort(); }
inline long CGameScriptInterface::GetBestScoreCoinGolfSnowSpire() const { abort(); }
inline long CGameScriptInterface::GetBestScoreShoveHaPenny() const { abort(); }
inline float CGameScriptInterface::GetBestTimeGuessTheAddition() const { abort(); }
inline bool CGameScriptInterface::IsHeroInTavernGame() const { abort(); }
inline long CGameScriptInterface::GetNumHousesOwned() const { abort(); }
inline void CGameScriptInterface::StartSneaking() const { abort(); }
inline long CGameScriptInterface::GetStealDuration(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::SetUseableByHero(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::SetOwnedByHero(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::SetTavernTableAvailableForUse(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::SetIsThingTurncoatable(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::SetIsThingForcePushable(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::SetIsThingLightningable(const CScriptThing&, bool) const { abort(); }
inline void CGameScriptInterface::SetIsThingEpicSpellable(const CScriptThing&, bool) const { abort(); }
inline bool CGameScriptInterface::IsThingTurncoated(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::AddCreatureScriptedMode(const CScriptThing&, const CCharString&) const { abort(); }
inline void CGameScriptInterface::RemoveCreatureScriptedMode(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::ForceShipsVisible() const { abort(); }
inline bool CGameScriptInterface::GetSleepingPositionAndOrientationFromBed(const CScriptThing&, const CScriptThing&, C3DVector&, C3DVector&) { abort(); }
inline void CGameScriptInterface::SetBedAvailability(const CScriptThing&, bool) { abort(); }
inline void CGameScriptInterface::RepopulateVillage(const CScriptThing&) const { abort(); }
inline void CGameScriptInterface::SmashAllWindowsWithinRadiusOfPoint(const C3DVector&, float) { abort(); }
inline CScriptThing CGameScriptInterface::SetResidency(const CScriptThing&, bool) { abort(); }
inline void CGameScriptInterface::SetThankingPhrase(CScriptThing, unsigned long) { abort(); }
inline unsigned long CGameScriptInterface::GetThankingPhrase(CScriptThing) { abort(); }
inline void CGameScriptInterface::ResetThankingPhrase(CScriptThing) { abort(); }
inline void CGameScriptInterface::SetIgnoringPhrase(CScriptThing, unsigned long) { abort(); }
inline unsigned long CGameScriptInterface::GetIgnoringPhrase(CScriptThing) { abort(); }
inline void CGameScriptInterface::ResetIgnoringPhrase(CScriptThing) { abort(); }
inline void CGameScriptInterface::SetWanderCentrePoint(CScriptThing, C3DVector) { abort(); }
inline C3DVector CGameScriptInterface::GetWanderCentrePoint(CScriptThing) { abort(); }
inline void CGameScriptInterface::ResetWanderCentrePoint(CScriptThing) { abort(); }
inline void CGameScriptInterface::SetWanderMinDistance(CScriptThing, float) { abort(); }
inline float CGameScriptInterface::GetWanderMinDistance(CScriptThing) { abort(); }
inline void CGameScriptInterface::ResetWanderMinDistance(CScriptThing) { abort(); }
inline void CGameScriptInterface::SetWanderMaxDistance(CScriptThing, float) { abort(); }
inline float CGameScriptInterface::GetWanderMaxDistance(CScriptThing) { abort(); }
inline void CGameScriptInterface::ResetWanderMaxDistance(CScriptThing) { abort(); }
inline void CGameScriptInterface::SetGossipCounter(CScriptThing, long) { abort(); }
inline long CGameScriptInterface::GetGossipCounter(CScriptThing) { abort(); }
inline void CGameScriptInterface::ResetGossipCounter(CScriptThing) { abort(); }
inline void CGameScriptInterface::SetMaxGossipPhrase(CScriptThing, long) { abort(); }
inline long CGameScriptInterface::GetMaxGossipPhrase(CScriptThing) { abort(); }
inline void CGameScriptInterface::ResetMaxGossipPhrase(CScriptThing) { abort(); }
inline void CGameScriptInterface::SetWarningPhrase(CScriptThing, unsigned long) { abort(); }
inline unsigned long CGameScriptInterface::GetWarningPhrase(CScriptThing) { abort(); }
inline void CGameScriptInterface::ResetWarningPhrase(CScriptThing) { abort(); }
inline void CGameScriptInterface::SetBeerRequestPhrase(CScriptThing, unsigned long) { abort(); }
inline unsigned long CGameScriptInterface::GetBeerRequestPhrase(CScriptThing) { abort(); }
inline void CGameScriptInterface::ResetBeerRequestPhrase(CScriptThing) { abort(); }
inline void CGameScriptInterface::SetScriptingStateGroup(CScriptThing, EScriptingStateGroups) { abort(); }
inline EScriptingStateGroups CGameScriptInterface::GetScriptingStateGroup(CScriptThing) { abort(); }
inline void CGameScriptInterface::ResetScriptingStateGroup(CScriptThing) { abort(); }
inline void CGameScriptInterface::SetMaxHeroReactionDistance(CScriptThing, float) { abort(); }
inline float CGameScriptInterface::GetMaxHeroReactionDistance(CScriptThing) { abort(); }
inline void CGameScriptInterface::ResetMaxHeroReactionDistance(CScriptThing) { abort(); }
inline void CGameScriptInterface::SetActionFrequency(CScriptThing, long) { abort(); }
inline long CGameScriptInterface::GetActionFrequency(CScriptThing) { abort(); }
inline void CGameScriptInterface::ResetActionFrequency(CScriptThing) { abort(); }
inline void CGameScriptInterface::SetActionFrequencyVariation(CScriptThing, float) { abort(); }
inline float CGameScriptInterface::GetActionFrequencyVariation(CScriptThing) { abort(); }
inline void CGameScriptInterface::ResetActionFrequencyVariation(CScriptThing) { abort(); }
inline void CGameScriptInterface::SetAction(CScriptThing, CCharString) { abort(); }
inline CCharString CGameScriptInterface::GetAction(CScriptThing) { abort(); }
inline void CGameScriptInterface::ResetAction(CScriptThing) { abort(); }
inline void CGameScriptInterface::SetFaceHeroForAction(CScriptThing, bool) { abort(); }
inline bool CGameScriptInterface::GetFaceHeroForAction(CScriptThing) { abort(); }
inline void CGameScriptInterface::ResetFaceHeroForAction(CScriptThing) { abort(); }
inline void CGameScriptInterface::SetTargetName(CScriptThing, CCharString) { abort(); }
inline CCharString CGameScriptInterface::GetTargetName(CScriptThing) { abort(); }
inline void CGameScriptInterface::ResetTargetName(CScriptThing) { abort(); }
inline void CGameScriptInterface::SetFollowDistance(CScriptThing, float) { abort(); }
inline float CGameScriptInterface::GetFollowDistance(CScriptThing) { abort(); }
inline void CGameScriptInterface::ResetFollowDistance(CScriptThing) { abort(); }
inline void CGameScriptInterface::SetAttackHeroOnSight(CScriptThing, bool) { abort(); }
inline bool CGameScriptInterface::GetAttackHeroOnSight(CScriptThing) { abort(); }
inline void CGameScriptInterface::ResetAttackHeroOnSight(CScriptThing) { abort(); }
inline void CGameScriptInterface::SetTimeToSpendHarassingHero(CScriptThing, long) { abort(); }
inline long CGameScriptInterface::GetTimeToSpendHarassingHero(CScriptThing) { abort(); }
inline void CGameScriptInterface::ResetTimeToSpendHarassingHero(CScriptThing) { abort(); }
inline void CGameScriptInterface::SetCombatNearbyEnemyFleeingBreakOffRange(CScriptThing, float) { abort(); }
inline float CGameScriptInterface::GetCombatNearbyEnemyFleeingBreakOffRange(CScriptThing) { abort(); }
inline void CGameScriptInterface::ResetCombatNearbyEnemyFleeingBreakOffRange(CScriptThing) { abort(); }
inline void CGameScriptInterface::SetCombatNearbyBreakOffRange(CScriptThing, float) { abort(); }
inline float CGameScriptInterface::GetCombatNearbyBreakOffRange(CScriptThing) { abort(); }
inline void CGameScriptInterface::ResetCombatNearbyBreakOffRange(CScriptThing) { abort(); }
inline void CGameScriptInterface::SetStealStealableItems(CScriptThing, bool) { abort(); }
inline bool CGameScriptInterface::GetStealStealableItems(CScriptThing) { abort(); }
inline void CGameScriptInterface::ResetStealStealableItems(CScriptThing) { abort(); }
inline void CGameScriptInterface::SetRecoverStealableItems(CScriptThing, bool) { abort(); }
inline bool CGameScriptInterface::GetRecoverStealableItems(CScriptThing) { abort(); }
inline void CGameScriptInterface::ResetRecoverStealableItems(CScriptThing) { abort(); }
inline void CGameScriptInterface::SetTakeStealableItemToRandomDestination(CScriptThing, bool) { abort(); }
inline bool CGameScriptInterface::GetTakeStealableItemToRandomDestination(CScriptThing) { abort(); }
inline void CGameScriptInterface::ResetTakeStealableItemToRandomDestination(CScriptThing) { abort(); }
inline void CGameScriptInterface::SetKillSelfAndStealableItemAfterReachingDestination(CScriptThing, bool) { abort(); }
inline bool CGameScriptInterface::GetKillSelfAndStealableItemAfterReachingDestination(CScriptThing) { abort(); }
inline void CGameScriptInterface::ResetKillSelfAndStealableItemAfterReachingDestination(CScriptThing) { abort(); }
inline void CGameScriptInterface::SetAllowedToFollow(CScriptThing, bool) { abort(); }
inline bool CGameScriptInterface::GetAllowedToFollow(CScriptThing) { abort(); }
inline void CGameScriptInterface::ResetAllowedToFollow(CScriptThing) { abort(); }
inline void CGameScriptInterface::SetTableName(CScriptThing, CCharString) { abort(); }
inline CCharString CGameScriptInterface::GetTableName(CScriptThing) { abort(); }
inline void CGameScriptInterface::ResetTableName(CScriptThing) { abort(); }
inline void CGameScriptInterface::SetSeatName(CScriptThing, CCharString) { abort(); }
inline CCharString CGameScriptInterface::GetSeatName(CScriptThing) { abort(); }
inline void CGameScriptInterface::ResetSeatName(CScriptThing) { abort(); }
inline void CGameScriptInterface::SetDisableHeadLooking(CScriptThing, bool) { abort(); }
inline bool CGameScriptInterface::GetDisableHeadLooking(CScriptThing) { abort(); }
inline void CGameScriptInterface::ResetDisableHeadLooking(CScriptThing) { abort(); }
inline void CGameScriptInterface::SetIsPushableByHero(CScriptThing, bool) { abort(); }
inline bool CGameScriptInterface::GetIsPushableByHero(CScriptThing) { abort(); }
inline void CGameScriptInterface::ResetIsPushableByHero(CScriptThing) { abort(); }
inline void CGameScriptInterface::SetLookForFiniteTime(CScriptThing, bool) { abort(); }
inline bool CGameScriptInterface::GetLookForFiniteTime(CScriptThing) { abort(); }
inline void CGameScriptInterface::ResetLookForFiniteTime(CScriptThing) { abort(); }
inline void CGameScriptInterface::SetAvoidRegionExits(CScriptThing, bool) { abort(); }
inline bool CGameScriptInterface::GetAvoidRegionExits(CScriptThing) { abort(); }
inline void CGameScriptInterface::ResetAvoidRegionExits(CScriptThing) { abort(); }
inline void CGameScriptInterface::SetTargetingDistanceOffset(CScriptThing, float) { abort(); }
inline float CGameScriptInterface::GetTargetingDistanceOffset(CScriptThing) { abort(); }
inline void CGameScriptInterface::ResetTargetingDistanceOffset(CScriptThing) { abort(); }
inline void CGameScriptInterface::SetPlayerUsingMeleeDummies(bool) { abort(); }
inline bool CGameScriptInterface::GetPlayerUsingMeleeDummies() { abort(); }
inline void CGameScriptInterface::SetPlayerUsingRangedDummies(bool) { abort(); }
inline bool CGameScriptInterface::GetPlayerUsingRangedDummies() { abort(); }
inline void CGameScriptInterface::SetPlayerUsingWillDummies(bool) { abort(); }
inline bool CGameScriptInterface::GetPlayerUsingWillDummies() { abort(); }
inline void CGameScriptInterface::SetCheapHeadLooking(bool) { abort(); }
inline bool CGameScriptInterface::GetCheapHeadLooking() { abort(); }
inline void CGameScriptInterface::SetQuitTavernGame(bool) { abort(); }
inline bool CGameScriptInterface::GetQuitTavernGame() { abort(); }
inline void CGameScriptInterface::SetPrizeTavernTable(bool) { abort(); }
inline bool CGameScriptInterface::GetPrizeTavernTable() { abort(); }
inline void CGameScriptInterface::SetBettingActive(bool) { abort(); }
inline bool CGameScriptInterface::GetBettingActive() { abort(); }
inline void CGameScriptInterface::SetBettingAccept(bool) { abort(); }
inline bool CGameScriptInterface::GetBettingAccept() { abort(); }
inline void CGameScriptInterface::SetBettingAmount(long) { abort(); }
inline long CGameScriptInterface::GetBettingAmount() { abort(); }
inline void CGameScriptInterface::SetCountBetMoneyDown(bool) { abort(); }
inline bool CGameScriptInterface::GetCountBetMoneyDown() { abort(); }
inline void CGameScriptInterface::SetSpotTheAdditionBeaten(bool) { abort(); }
inline bool CGameScriptInterface::GetSpotTheAdditionBeaten() { abort(); }
inline void CGameScriptInterface::SetGlobalTargetingDistanceOffset(float) { abort(); }
inline float CGameScriptInterface::GetGlobalTargetingDistanceOffset() { abort(); }
inline void CGameScriptInterface::SetTradingPriceMult(float) { abort(); }
inline float CGameScriptInterface::GetTradingPriceMult() { abort(); }
inline void CGameScriptInterface::SetBoastingEnabled(bool) { abort(); }
inline bool CGameScriptInterface::GetBoastingEnabled() { abort(); }
inline void CGameScriptInterface::SetActiveGossipCategories(CCharString, bool) { abort(); }
inline bool* CGameScriptInterface::GetActiveGossipCategories(CCharString) { abort(); }
inline const std::map<CCharString,bool,std::less<CCharString>,std::allocator<std::pair<CCharString const,bool> > >& CGameScriptInterface::GetActiveGossipCategories() { abort(); }
inline int CGameScriptInterface::GetActiveGossipCategoriesSize() { abort(); }
inline void CGameScriptInterface::ClearActiveGossipCategories() { abort(); }
inline bool* CGameScriptInterface::GetIsGossipForPlayer(CCharString) { abort(); }
inline const std::map<CCharString,bool,std::less<CCharString>,std::allocator<std::pair<CCharString const,bool> > >& CGameScriptInterface::GetIsGossipForPlayer() { abort(); }
inline int CGameScriptInterface::GetIsGossipForPlayerSize() { abort(); }
inline void CGameScriptInterface::ClearIsGossipForPlayer() { abort(); }
inline void CGameScriptInterface::SetGossip(CCharString, CCharString, long) { abort(); }
inline CCharString CGameScriptInterface::GetGossip(CCharString, long) { abort(); }
inline const std::vector<CCharString,std::allocator<CCharString> >* CGameScriptInterface::GetGossip(CCharString) { abort(); }
inline int CGameScriptInterface::GetGossipSize(CCharString) { abort(); }
inline void CGameScriptInterface::ClearGossip(CCharString) { abort(); }
inline void CGameScriptInterface::RemoveGossip(CCharString) { abort(); }
inline void CGameScriptInterface::AddGossip(CCharString, CCharString) { abort(); }
inline void CGameScriptInterface::AddGossip(CCharString) { abort(); }
inline void CGameScriptInterface::SetGossipVillages(CCharString, CCharString, long) { abort(); }
inline CCharString CGameScriptInterface::GetGossipVillages(CCharString, long) { abort(); }
inline const std::vector<CCharString,std::allocator<CCharString> >* CGameScriptInterface::GetGossipVillages(CCharString) { abort(); }
inline int CGameScriptInterface::GetGossipVillagesSize(CCharString) { abort(); }
inline void CGameScriptInterface::ClearGossipVillages(CCharString) { abort(); }
inline void CGameScriptInterface::RemoveGossipVillages(CCharString) { abort(); }
inline void CGameScriptInterface::AddGossipVillages(CCharString, CCharString) { abort(); }
inline void CGameScriptInterface::AddGossipVillages(CCharString) { abort(); }
inline void CGameScriptInterface::SetGossipFactions(CCharString, CCharString, long) { abort(); }
inline CCharString CGameScriptInterface::GetGossipFactions(CCharString, long) { abort(); }
inline const std::vector<CCharString,std::allocator<CCharString> >* CGameScriptInterface::GetGossipFactions(CCharString) { abort(); }
inline int CGameScriptInterface::GetGossipFactionsSize(CCharString) { abort(); }
inline void CGameScriptInterface::ClearGossipFactions(CCharString) { abort(); }
inline void CGameScriptInterface::RemoveGossipFactions(CCharString) { abort(); }
inline void CGameScriptInterface::AddGossipFactions(CCharString, CCharString) { abort(); }
inline void CGameScriptInterface::AddGossipFactions(CCharString) { abort(); }
inline void CGameScriptInterface::SetTrapAsActive(const CScriptThing&, bool) const { abort(); }
inline bool CMainGameComponent::Run(CGameComponent**) { abort(); }
inline void CMainGameComponent::ChangeTextureColourDepth(long) { abort(); }
inline void CMainGameComponent::OnPreDeviceReset() { abort(); }
inline bool CMainGameComponent::OnPostDeviceReset() { abort(); }
inline void CGameComponent::Init() { abort(); }
inline void CGameComponent::SetQuit() { abort(); }
inline void CGameDefinitionManager::InitAndCompile() { abort(); }
inline bool CResourceList::HandleFailedAllocation(unsigned long) { abort(); }
inline bool CResource::UnloadResource() { abort(); }
inline unsigned long CResource::GetUnloadableMemory() const { abort(); }
inline bool CResource::IsResourceLoaded() const { abort(); }
inline void CResource::OnResourceLoaded() { abort(); }
inline bool CResource::CanAbortResourceLoad(long) const { abort(); }
inline void CResource::OnResourceLoadAborted() { abort(); }
inline unsigned long CResource::GetDebugMemoryInUse() const { abort(); }
inline void CResource::ResetDebugMemoryInUse() { abort(); }
inline void CIVCountedPointeeBase::Delete() const { abort(); }
template<class T> static void requireFixture(T member) { assert(member!=0); }
inline bool CGameScriptInterface::IsThingAwareOfOtherThingInAnyWay(const CScriptThing&,const CScriptThing&) const { abort(); }
namespace {
struct SensedAddress {
    static bool call(const CGameScriptInterface& script,const CScriptThing& a,const CScriptThing& b,long sense) {
        return script.CanThingBe_Sensed_ByOtherThing(a,b,sense);
    }
};
}
static unsigned cases;
int main(){
 requireFixture(&CThing::GetPos);
 requireFixture(&CTCPerceiveThing::GetPerceivedThing);
 requireFixture(&CTCPerceiveThing::IsAwareOfThing);
 requireFixture(&CTCPerceiveThing::GetSoundRadius);
 requireFixture(&CTCPerceiveThing::GetSmellRadius);
 requireFixture(&CTCPerceiveThing::GetSightRadius);
 requireFixture(&CTCPerceiveThing::GetExtendedSightRadius);
 requireFixture(&CTCPerceiveThing::GetFOV);
 requireFixture(&CScriptThing::GetPThing);
 requireFixture(&CScriptThing::IsAlive);
 C3DVector (CTCPhysicsBase::*facingGetter)() const=&CTCPhysicsBase::GetFacingVector;
 requireFixture(facingGetter);
 CGame game;CMainGameComponentInit init;CMainGameComponent component(game,init);CGameDefinitionManager defs;CWorld world;CPlayerManager players;CDisplayEngine display;
 CGameScriptInterface script(component,defs,world,players,display);
 CThing observed,observer;CScriptThing a,b;
 FixturePhysics physics(observer);CTCPerceiveThing perception(observer);
 viewedThing=&observed;observerThing=&observer;viewedScript=&a;
 observer.PhysicsTC=&physics;
 typedef std::pair<ETCInterfaceType,CTCBase*> Entry;
 Entry entries[2];entries[0].first=TCI_PERCEIVE_THING;entries[0].second=&perception;entries[1].first=(ETCInterfaceType)999;entries[1].second=0;
 observer.Components._M_start=entries;observer.Components._M_finish=entries+1;observer.Components._M_end_of_storage._M_data=entries+2;observer.Components.Dirty=false;
 memset(observer.UsingComponents._M_w,0,sizeof(observer.UsingComponents._M_w));observer.UsingComponents._M_w[TCI_PERCEIVE_THING/(8*sizeof(unsigned long))]|=1UL<<(TCI_PERCEIVE_THING%(8*sizeof(unsigned long)));
 observerPos=C3DVector(0,0,0);viewedPos=C3DVector(1,0,0);facing=C3DVector(1,0,0);angle=0.25f;
 perception.SoundRadius=2;perception.SmellRadius=1;perception.SightRadius=2;perception.ExtendedSightRadius=4;
 for(unsigned i=0;i<128;++i){unsigned int word=((i<64?128U:127U)<<23)|((i&63U)<<17);float value;memcpy(&value,&word,4);value=(float)(1.0/sqrt(value));memcpy(&word,&value,4);GFastOneOverSqrtTable[i]=(word&0x00ffffffU)>>15;}
 // Toggle every cached flag independently. Check all five selectors.
 for(unsigned bits=0;bits<32;++bits)for(long sense=-1;sense<=7;++sense){
  viewedAlive=observerAlive=true;currentTarget=&observed;
  perception.LineOfSight=(bits&1)!=0;perception.ExtendedLineOfSight=(bits&2)!=0;perception.Smelt=(bits&4)!=0;perception.Heard=(bits&8)!=0;perception.AwarenessTimer=(bits&16)?1.0f:0.0f;
  aliveCalls=thingCalls=posCalls=facingCalls=radiusCalls=0;
  bool expected=sense>=1&&sense<=5&&((bits>>(sense-1))&1)!=0;
  assert(SensedAddress::call(script,a,b,sense)==expected);assert(aliveCalls==2&&thingCalls==2&&posCalls==0&&radiusCalls==0&&facingCalls==0);++cases;
 }
 // Radius boundaries and front/back cone directions, with no cached target or a different target.
 for(unsigned cached=0;cached<2;++cached)for(unsigned far=0;far<5;++far)for(unsigned back=0;back<2;++back)for(long sense=1;sense<=5;++sense){
  viewedAlive=observerAlive=true;currentTarget=cached?&observer:0;
  const float distances[]={0.5f,1,2,4,8};float distance=distances[far];viewedPos=C3DVector(back?-distance:distance,0,0);
  bool expected=false;
  if(sense==3)expected=distance<=1;
  else if(sense==4)expected=distance<=2;
  else if(sense==5&&distance<=2)expected=true;
  else expected=distance<=(sense==1?2.0f:4.0f)&&!back;
  aliveCalls=thingCalls=posCalls=facingCalls=radiusCalls=0;
  assert(SensedAddress::call(script,a,b,sense)==expected);assert(aliveCalls==2&&thingCalls==2);++cases;
 }
 for(unsigned dead=0;dead<3;++dead)for(long sense=0;sense<=6;++sense){viewedAlive=(dead&1)!=0;observerAlive=(dead&2)!=0;aliveCalls=thingCalls=posCalls=facingCalls=radiusCalls=0;assert(!SensedAddress::call(script,a,b,sense));assert(thingCalls==0&&posCalls==0&&facingCalls==0&&radiusCalls==0);++cases;}
 viewedAlive=observerAlive=true;memset(observer.UsingComponents._M_w,0,sizeof(observer.UsingComponents._M_w));for(long sense=0;sense<=6;++sense){assert(!SensedAddress::call(script,a,b,sense));++cases;}
 // Cached-target shortcut, exactly on the perpendicular cone boundary, and
 // S5 smell/sound preference are covered at positive/negative coordinates.
 viewedAlive=observerAlive=true; observer.UsingComponents._M_w[TCI_PERCEIVE_THING/(8*sizeof(unsigned long))]|=1UL<<(TCI_PERCEIVE_THING%(8*sizeof(unsigned long)));
 for(int sign=-1;sign<=1;sign+=2) for(int mul=0;mul<4;++mul)
 for(int smell=0;smell<4;++smell) for(int sound=0;sound<4;++sound) {
  currentTarget=0;viewedPos=C3DVector(sign*mul,0,0);
  perception.SoundRadius=(float)sound;perception.SmellRadius=(float)smell;
  perception.ExtendedSightRadius=0;aliveCalls=thingCalls=posCalls=facingCalls=radiusCalls=0;
  assert(SensedAddress::call(script,a,b,5)==(mul<=smell || mul<=sound));
  assert(aliveCalls==2 && thingCalls==2 && facingCalls==0);++cases;
 }
 observer.Components._M_start=observer.Components._M_finish=observer.Components._M_end_of_storage._M_data=0;
 printf("0089c910_TEST PASS\n");fprintf(stderr,"%u cases\n",cases);return 0;
}