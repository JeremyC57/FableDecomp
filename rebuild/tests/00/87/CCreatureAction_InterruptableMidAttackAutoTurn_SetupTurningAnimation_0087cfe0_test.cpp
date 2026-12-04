#define FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE
#define FABLE_RETAIL_CTHINGCREATUREBASE_HEROCOMBATDEF
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMQUERY
#define FABLE_RETAIL_CTCOBJECTAUGMENTATIONS
#define FABLE_RETAIL_CTCCARRYING_MEMBERS
#define FABLE_RETAIL_HITLOCATIONS_BOUND
#define FABLE_RETAIL_HITLOCATIONS_ACTIVATE_PASS30
#define FABLE_RETAIL_HITLOCATION_ARMOUR_LOOKUP
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_COUNT_FIRST
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_COUNT_FIRST
#define FABLE_RETAIL_CANIMATIONSET
#define FABLE_RETAIL_CTC_HITLOCATIONS
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONSTRUCTORS
#define FABLE_RETAIL_CTHING_HASTC_FORCEINLINE
#define FABLE_RETAIL_CANIMATIONENTRY_GETCOMPONENT_BODY
#define FABLE_RETAIL_CDEFSTRING_FORCEINLINE_GETSTRING
#define FABLE_RETAIL_CDEFSTRING_NOTEQUAL
#define FABLE_RETAIL_WEAPON_ARROW_TRAIL_PASS26
#define FABLE_RETAIL_CDRAWABILITYBUTTONS_WEAPONABILITIES_PASS27
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CARMOURDEF_AUGMENTATIONRESPONSE
#define FABLE_RETAIL_MINION_SORT_POINTER_TRAITS_PASS31
#define FABLE_RETAIL_MINION_HEAP_ORIGINAL_ABI_PASS31
// Leaf: ?Initialise@CCreatureAction_InterruptableMidAttackAutoTurn@@UAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_INTERRUPTABLE_AUTOTURN_PASS30
#define FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLEMIDATTACKAUTOTURN_VIRTUAL_MODEL
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCOMBATACTIONGENERICSTRIKERESPONSEKNOCKDOWN
#define FABLE_RETAIL_CCOMBATACTIONGENERICSTRIKERESPONSEKNOCKDOWN_IMPLICIT_DTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_HASTC_MATERIALISED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_CROSSWITHUP
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_CTOR_INLINE
#define FABLE_RETAIL_GFANGLES_SIGNED_ROUNDING
#define FABLE_RETAIL_MATH_TRIG_TWO_PI
#define FABLE_RETAIL_CVECTORMAP_ORIGINAL_FIND
#define FABLE_RETAIL_CANIMATIONENTRY_GETCOMPONENT
#define FABLE_RETAIL_CANIMATIONENTRY_GETROTATION
#define FABLE_RETAIL_ANIMCOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_DISPLAYENGINE
#define FABLE_RETAIL_CDISPLAYENGINE_STARTSCREENFADEOUT
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_ASSERT_DEAD_ARM

#include "fable_assert.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CAnimComponentCombatMisc.h"
#include "engine/CAnimComponentCombatFlourishTargetOffset.h"
#include "engine/CAnimComponentStrikeResponseAnim.h"
#include "engine/CAnimationEntry.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CRightHandedSet.h"
#include "engine/CRGBColour.h"
#include "engine/CMainGameComponent.h"
#include "engine/CDisplayEngine.h"
#include "engine/ECombatAbilityDataType.h"
#include "engine/CTCCombat.h"
#include "engine/CCreatureAction_InterruptableMidAttackAutoTurn.h"
#include "engine/CCombatAction_GenericStrikeResponseKnockdown.h"
#include "engine/GFAngles.h"
#include "engine/GFSin.h"
#include "engine/GFCos.h"
#include "engine/GFIsNonZero.h"
#include "engine/GFSqr.h"
#include "engine/ThingAlive.h"

#include "fable_string.h"

#include "engine/CThingCreatureBase.h"
#include "engine/CTCBase.h"
#include "engine/CAnimationEntry.h"
#include "engine/CAnimComponentCombatMisc.h"
#include "engine/CAnimationSet.h"
#include "engine/CDefString.h"
#include "engine/CHeroCombatDef.h"
#include "engine/CMeleeCombatAbilityDef.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCHitLocations.h"
#include "engine/EObjectAugmentationType.h"
#include "engine/CTCObjectAugmentations.h"
#include "engine/CArmourDef.h"
#include "engine/ThingAlive.h"
#include "engine/CCreatureAction_InterruptableMidAttackAutoTurn.h"
#include "engine/CSoundPair.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

CVectorMap<EAnimComponent, CIVCountedPointer<CAnimComponentBase> > CAnimationEntry::RegisteredComponentDefaults;
typedef CCreatureAction_InterruptableMidAttackAutoTurn Action;
template<class T> union Storage { unsigned long alignment; unsigned char bytes[sizeof(T)]; };

static Storage<Action> action;
static Storage<CThingCreatureBase> creature;
static Storage<CTCPhysicsBase> physics;
static Storage<CAnimationEntry> animation;
static Storage<CAnimComponentCombatMisc> misc;
static Storage<CAnimComponentCombatFlourishTargetOffset> offsetComponent;
static Storage<CAnimComponentStrikeResponseAnim> responseComponent;
static Storage<CMainGameComponent> game;
static Storage<CDisplayEngine> display;
static Storage<CTCCombat> combat;
static bool primaryFlourish, hasTarget, targetDead, targetOffset;
static Storage<CThingCreatureBase> target;
static Storage<CTCPhysicsBase> targetPhysics;
static unsigned targetPositionCalls, targetFrameCalls, placed;
static float distance, targetAngle;
extern const double TWO_PI = (double)6.2831855f;

static unsigned fades, copies, comparisons;
CMainGameComponent* CMainGameComponent::PMainGameComponent=reinterpret_cast<CMainGameComponent*>(game.bytes);
static const CCharString* selectedName;
static float expectedTurn, actualTurn, animTurn, appliedTurn;
static unsigned stage, facingCalls, frameCalls, checks, modeQueries;
enum { CandidateCount = 5 };
static Storage<CAnimationEntry> choices[CandidateCount];
static const CAnimationEntry* ordered[CandidateCount];
static float rotations[CandidateCount];
static unsigned choiceCount, filteredCases, fallbackCases, bothSides;
struct ActionCalls {
    bool IsFlourish() const {
        requireAction(this);
        ++modeQueries;
        return false;
    }
    static void requireAction(const ActionCalls* ptr) {
        if (reinterpret_cast<const unsigned char*>(ptr) != action.bytes) abort();
    }
};

static bool closef(float x, float y) { return fabs(x-y)<0.00001f; }
static void require(bool value) { if (!value) abort(); }

CCharString::CCharString(const char* text,long length) {
    require(stage==0 && !strcmp(text,"STRIKE_MEDIUM_FRONT") && length==-1);
    selectedName=this;
}
CCharString::~CCharString() {}
CCharString::CCharString(const CCharString& other) : PStringData(other.PStringData) {
    require(!PStringData && stage==6); ++copies;
}
bool CCharString::operator!=(const char* text) const {
    require(!PStringData && text && text[0]==0 && stage==6); ++comparisons; return false;
}
void CDisplayEngine::StartScreenFadeOut(float fadeOut,float fadeIn,CRGBColour colour,float duration) {
    require(this==reinterpret_cast<CDisplayEngine*>(display.bytes));
    require(closef(fadeOut,.1f) && closef(fadeIn,.1f) && closef(duration,.25f));
    const unsigned char* bytes=reinterpret_cast<const unsigned char*>(&colour);
    for(unsigned j=0;j<4;++j) require(bytes[j]==255);
    require(stage==6 && primaryFlourish); ++fades;
}
void CCombatActionBase::SetCombatAnimation(const CCharString& value) {
    require(this==reinterpret_cast<Action*>(action.bytes) && selectedName==&value && stage==0);
    ++stage;
}
CBaseObject* CBaseIntelligentPointer::GetPItem() const {
    if (reinterpret_cast<const unsigned char*>(this)==action.bytes+0xa8)
        return stage>=6 && hasTarget ? reinterpret_cast<CThingCreatureBase*>(target.bytes) : 0;
    require(reinterpret_cast<const unsigned char*>(this)==action.bytes+8);
    return reinterpret_cast<CThingCreatureBase*>(creature.bytes);
}
void CCombatActionBase::SetCombatAnimation(const std::vector<const CAnimationEntry*>& candidates) {
    require(stage==1 && facingCalls==1 && modeQueries>=1);
    const CAnimationEntry* keep[CandidateCount];
    unsigned accepted=0;
    for(unsigned i=0;i<choiceCount;++i) {
        double k=cos((expectedTurn-rotations[i])*6.2831854820251465);
        if(k>cos(0.78539819)) keep[accepted++]=ordered[i];
    }
    if(!accepted && choiceCount) ++fallbackCases;
    if(accepted && accepted<choiceCount) ++bothSides;
    if(accepted) ++filteredCases;
    unsigned count=accepted ? accepted : choiceCount;
    require(candidates.size()==count);
    for(unsigned i=0;i<count;++i)
        require(candidates[i]==(accepted ? keep[i] : ordered[i]));
    ++stage;
}
void CCombatActionBase::Initialise() {
    require(stage==2);
    reinterpret_cast<CAnimComponentCombatMisc*>(misc.bytes)->MeleeFlourish=primaryFlourish;
    ++stage;
}
void CAnimationEntry::GetRotationInAnimation(float& output) const {
    if(stage==1) {
        require(BankIndex>=0 && BankIndex<CandidateCount && this==ordered[BankIndex]);
        output=rotations[BankIndex];
        return;
    }
    require(this==reinterpret_cast<const CAnimationEntry*>(animation.bytes) && stage==3);
    ++stage; output=animTurn;
}
void C3DVector::Rotate(const C3DVector& axis,float turn) {
    require(stage==4 && facingCalls==2 && closef(axis.X,0) && closef(axis.Y,0) && closef(axis.Z,1));
    ++stage; appliedTurn=turn;
    double angle=turn*6.2831854820251465;
    float x=X, y=Y;
    X=(float)(x*cos(angle)-y*sin(angle));
    Y=(float)(x*sin(angle)+y*cos(angle));
}
struct PhysicsCalls {
    C3DVector Facing() const {
        require(this==reinterpret_cast<const PhysicsCalls*>(physics.bytes));
        ++facingCalls; return C3DVector(1,0,0);
    }
    void SetTargetPosition(const C3DVector& pos) {
        require(this==reinterpret_cast<PhysicsCalls*>(targetPhysics.bytes));
        require(stage==6 && targetPositionCalls++==0 && facingCalls==3);
        require(closef(pos.X,2.0f+distance*(float)cos(TWO_PI*targetAngle)));
        require(closef(pos.Y,3.0f-distance*(float)sin(TWO_PI*targetAngle)));
        require(closef(pos.Z,-4.0f));
    }
    void SetTargetFrame(const CRightHandedSet& frame) {
        require(this==reinterpret_cast<PhysicsCalls*>(targetPhysics.bytes));
        require(stage==6 && targetPositionCalls==1 && targetFrameCalls++==0);
        const C3DVector& facing=frame.GetForward();
        require(closef(facing.X,-distance*(float)cos(TWO_PI*targetAngle)));
        require(closef(facing.Y,distance*(float)sin(TWO_PI*targetAngle)) && closef(facing.Z,0));
    }
    void Apply(const CRightHandedSet& frame) {
        require(stage==5 && facingCalls==2 && this==reinterpret_cast<PhysicsCalls*>(physics.bytes));
        ++stage; ++frameCalls;
        const C3DVector& forward=frame.GetForward();
        double rad=(expectedTurn-animTurn)*6.2831854820251465;
        require(closef(forward.X,(float)cos(rad)) && closef(forward.Y,(float)sin(rad)) && closef(forward.Z,0));
    }
};
template<class F> void* entryPoint(F f) {
    void* entry = 0;
#if defined(__GNUC__) && !defined(_MSC_VER)
    struct MemberPointer { void* function; long adjustment; } member;
    require(sizeof(member) == sizeof(f));
    memcpy(&member, &f, sizeof(f));
    require(member.adjustment == 0);
    entry = member.function;
#else
    require(sizeof(entry) == sizeof(f));
    memcpy(&entry, &f, sizeof(entry));
#endif
    return entry;
}
static void putPointer(unsigned char* p,void* value) { memcpy(p,&value,sizeof(value)); }

extern "C" void unenteredFlourishOrComponentEdge() { fputs("unexpected optional edge\n",stderr); abort(); }
int main() {
    typedef std::pair<EAnimComponent, CIVCountedPointer<CAnimComponentBase> > RegisteredComponent;
    Storage<RegisteredComponent> components[3];
    memset(components,0,sizeof(components));
    const EAnimComponent kinds[]={ANIM_COMPONENT_COMBAT_MISC,ANIM_COMPONENT_COMBAT_FLOURISH_TARGET_OFFSET,ANIM_COMPONENT_STRIKE_RESPONSE_ANIM};
    unsigned char* compPointers[]={misc.bytes,offsetComponent.bytes,responseComponent.bytes};
    for(unsigned j=0;j<3;++j) {
        memcpy(components[j].bytes,&kinds[j],sizeof(EAnimComponent));
        putPointer(components[j].bytes+sizeof(EAnimComponent),compPointers[j]);
    }
    unsigned char* registry=reinterpret_cast<unsigned char*>(&CAnimationEntry::RegisteredComponentDefaults);
    putPointer(registry,components); putPointer(registry+4,components+3); putPointer(registry+8,components+3);
    putPointer(game.bytes+0x28,display.bytes);
    typedef std::pair<ETCInterfaceType, CTCBase*> TCEntry;
    Storage<TCEntry> tc;
    ETCInterfaceType combatType=TCI_COMBAT;
    memcpy(tc.bytes,&combatType,sizeof(combatType)); putPointer(tc.bytes+4,combat.bytes);
    // GCC emits two destructor entries in the physical virtual table. The named
    // facing query precedes that slot in its declared owner.
#if defined(__GNUC__) && !defined(_MSC_VER)
    enum { extraDestructorSlot = 1 };
#else
    enum { extraDestructorSlot = 0 };
#endif
    void* actionSlots[81+extraDestructorSlot]={0};
    actionSlots[0x54/4 + extraDestructorSlot]=entryPoint(&ActionCalls::IsFlourish);
    void* slots[76+extraDestructorSlot]={0};
    slots[0x118/4]=entryPoint(&PhysicsCalls::Facing);
    slots[0x12c/4 + extraDestructorSlot]=entryPoint(&PhysicsCalls::Apply);
    putPointer(physics.bytes,slots);
    putPointer(creature.bytes+0x60,physics.bytes);
    const float origin[3]={2,3,-4}; memcpy(physics.bytes+0x0c,origin,sizeof(origin));
    void* targetSlots[76+extraDestructorSlot]={0};
    targetSlots[0x78/4 + extraDestructorSlot]=entryPoint(&PhysicsCalls::SetTargetPosition);
    targetSlots[0x12c/4 + extraDestructorSlot]=entryPoint(&PhysicsCalls::SetTargetFrame);
    putPointer(targetPhysics.bytes,targetSlots); putPointer(target.bytes+0x60,targetPhysics.bytes);
    for(unsigned i=0;i!=512;++i) {
        memset(action.bytes,0,sizeof(action.bytes));
        putPointer(action.bytes,actionSlots);
        Action& a=*reinterpret_cast<Action*>(action.bytes);
        putPointer(action.bytes+0x74,animation.bytes);
        float x = i%8==0 ? 1.125f : i%8==1 ? -1.125f : (float)cos(i*0.013);
        float y = i%4<2 ? 0.75f : -0.75f;
        a.RequiredFacing=C3DVector(x,y,0);
        float clamped=x < -1 ? -1 : x > 1 ? 1 : x;
        expectedTurn=(float)(acos(clamped)*0.15915494f)*(y>0 ? -1 : 1);
        bool haveAbility=(i&2)!=0, hasTC=(i&4)!=0;
        primaryFlourish=(i&1)!=0;
        targetOffset=(i&8)!=0;
        hasTarget=(i&16)!=0;
        targetDead=(i&32)!=0;
        target.bytes[0x91]=targetDead ? 1:0;
        CAnimComponentCombatFlourishTargetOffset& offset=*reinterpret_cast<CAnimComponentCombatFlourishTargetOffset*>(offsetComponent.bytes);
        offset.TargetOffset=targetOffset;
        distance=offset.TargetOffsetVector.X=(1+(i%15))*0.25f;
        targetAngle=offset.TargetOffsetVector.Y=(float)((int)(i%19)-9)/16;
        targetPositionCalls=targetFrameCalls=0;
        reinterpret_cast<CAnimComponentCombatMisc*>(misc.bytes)->MeleeFlourish=false;
        combat.bytes[0x94]=0;
        unsigned long abilityWords[2]={0,8};
        if(haveAbility) putPointer(action.bytes+0xb8,abilityWords);
        unsigned long flags=hasTC ? 1UL<<16 : 0;
        memcpy(creature.bytes+0x24,&flags,sizeof(flags));
        putPointer(creature.bytes+0x44,tc.bytes); putPointer(creature.bytes+0x48,tc.bytes+sizeof(TCEntry));
        putPointer(creature.bytes+0x4c,tc.bytes+sizeof(TCEntry));
        fades=copies=comparisons=0;
        choiceCount=i%6;
        for(unsigned j=0;j<choiceCount;++j) {
            CAnimationEntry* e=reinterpret_cast<CAnimationEntry*>(choices[j].bytes);
            e->BankIndex=j; ordered[j]=e;
            const float offsets[5]={0.03f,-0.09f,0.22f,-0.4f,0.36f};
            rotations[j]=expectedTurn + ((i%3)==0 ? 0.333f : offsets[(j+i)%5]);
        }
        putPointer(action.bytes+0xf0,ordered);
        putPointer(action.bytes+0xf4,ordered+choiceCount);
        putPointer(action.bytes+0xf8,ordered+choiceCount);
        animTurn=(float)((int)(i%67)-33)/64.0f;
        stage=facingCalls=frameCalls=modeQueries=0;
        a.Action::Initialise();
        bool shouldPlace=primaryFlourish && targetOffset && hasTarget && !targetDead;
        require(targetPositionCalls==unsigned(shouldPlace) && targetFrameCalls==unsigned(shouldPlace));
        placed+=targetPositionCalls;
        require(stage==6 && facingCalls==2+unsigned(shouldPlace) && frameCalls==1 && closef(appliedTurn,expectedTurn-animTurn));
        require(fades==unsigned(primaryFlourish) && copies==unsigned(primaryFlourish) && comparisons==unsigned(primaryFlourish));
        require((combat.bytes[0x94]!=0)==(haveAbility && hasTC) && abilityWords[1]==8);
        ++checks;
    }
    memset(registry,0,3*sizeof(void*));
    require(filteredCases && fallbackCases && bothSides && placed==32);
    printf("0087d590_TEST PASS 0087cfe0_TEST PASS 0087d590/0087cfe0 animation, ability, fade and target PASS cases=%u any=%u fallback=%u partial=%u placed=%u\n",
        checks,filteredCases,fallbackCases,bothSides,placed);
    return 0;
}

namespace std {

void* FABLE_FASTCALL __copy_trivial(const void* first, const void* last, void* result)
{
    if (last != first) {
        result = static_cast<char*>(memmove(result, first,
            static_cast<const char*>(last) - static_cast<const char*>(first))) +
            (static_cast<const char*>(last) - static_cast<const char*>(first));
    }
    return result;
}
}

template std::_Vector_base<const CAnimationEntry*,std::allocator<const CAnimationEntry*> >::_Vector_base(size_t,const std::allocator<const CAnimationEntry*>&);
CDefStringTable GDefStringTable;
CCharString CDefStringTable::GetString(long) const { abort(); }
bool CDefString::operator!=(const char*) const { abort(); }
bool CTCObjectAugmentations::HasAugmentationOfType(EObjectAugmentationType) const { abort(); }
bool CThingCreatureBase::SetCurrentAction(const CCreatureActionBase&) { abort(); }
const CAnimationEntry& CAnimationSet::GetAnim(const CCharString&,long,const CAnimFilterBase&) const { abort(); }
const CAnimationSet& CThingCreatureBase::GetCombatAnimationSet() const { abort(); }
CDefPointer<const CHeroCombatDef> CThingCreatureBase::GetPHeroCombatDef() const { abort(); }
CTCCreatureModeManager::CModeBase& CTCCreatureModeManager::GetCurrentMode() const { abort(); }
CThing* CTCCarrying::GetThingInPrimarySlot() const { abort(); }
const NHitLocations::CHitLocation* CTCHitLocations::GetPDefaultHitLocation() const { abort(); }
CBaseIntelligentPointer::~CBaseIntelligentPointer() {}
CCombatActionBase::~CCombatActionBase() { abort(); }
CCombatAction_GenericStrikeResponseKnockdown::CCombatAction_GenericStrikeResponseKnockdown(
    CThingCreatureBase& creature, const CThing*, const CCharString&)
    : CCombatActionBase((abort(),creature),250,CSoundPair()) { abort(); }

// Test doubles for unentered engine virtuals referenced by the real action class vtables.
C3DVector CCombatActionBase::GetActionMovementVector() const { abort(); }
C3DVector CCombatActionBase::GetNextPos() const { abort(); }
CCharString CCombatActionBase::GetStrikeEventHelperName() const { abort(); }
CCreatureActionBase * CCombatActionBase::Clone() const { abort(); }
CTCWeaponTrail * CCombatActionBase::GetWeaponTrailUsedInStrikeAction(long &) const { abort(); }
bool CCombatActionBase::AllowsCombinationAnims() const { abort(); }
bool CCombatActionBase::IsActionReadyForInterruption() const { abort(); }
bool CCombatActionBase::IsActionReadyForInterruptionByMovement(C3DVector const &) const { abort(); }
bool CCombatActionBase::IsActionWithStrikeEventHelperName() const { abort(); }
bool CCombatActionBase::IsBlockCounter() const { abort(); }
bool CCombatActionBase::IsBlockable() const { abort(); }
bool CCombatActionBase::IsDecapitatingAttack() const { abort(); }
bool CCombatActionBase::IsKnockdownStrike() const { abort(); }
bool CCombatActionBase::IsMeleeFlourish() const { abort(); }
bool CCombatActionBase::IsMovementUsingPhysics() const { abort(); }
bool CCombatActionBase::IsStrikeAction() const { abort(); }
bool CCombatActionBase::IsStrikeEvent(long) const { abort(); }
bool CCombatActionBase::IsStrikeEventActive() const { abort(); }
bool CCombatActionBase::IsStrikeEventFinishedBeingActive() const { abort(); }
bool CCombatActionBase::IsToAlignWithGroundNormal() const { abort(); }
bool CCombatActionBase::IsToFaceTarget() const { abort(); }
bool CCombatActionBase::IsToFaceTargetAtStart() const { abort(); }
bool CCombatActionBase::IsToHitProneThings() const { abort(); }
bool CCombatActionBase::IsToPerformActionOnStrike() const { abort(); }
bool CCombatActionBase::IsToUseRotationInAnimation() const { abort(); }
bool CCombatActionBase::IsUsingAnimationMovement() const { abort(); }
bool CCombatActionBase::IsVitalStrike() const { abort(); }
bool CCreatureActionBase::CanAnimationTransitionOut() const { abort(); }
bool CCreatureActionBase::IsAbleToBeAttacked() const { abort(); }
bool CCreatureActionBase::IsAffectedByHaste() const { abort(); }
bool CCreatureActionBase::IsAffectedByHeroStats() const { abort(); }
bool CCreatureActionBase::IsAllowingAnimationMovementToMoveSpeakAndWaitCameras() const { abort(); }
bool CCreatureActionBase::IsAlwaysPhysicsPushableBySelfAvoidance() const { abort(); }
bool CCreatureActionBase::IsAlwaysUseAnimationMovement() const { abort(); }
bool CCreatureActionBase::IsClearingMovementVector() const { abort(); }
bool CCreatureActionBase::IsOverrideableByActionOfSamePriority() const { abort(); }
bool CCreatureActionBase::IsPartOfComboChain() const { abort(); }
bool CCreatureActionBase::IsPhysicsPushableByHero() const { abort(); }
bool CCreatureActionBase::IsPlayHitResponse() const { abort(); }
bool CCreatureActionBase::IsPlayingAnimation() const { abort(); }
bool CCreatureActionBase::IsPreventingLookTurning() const { abort(); }
bool CCreatureActionBase::IsPreventingNormalMovement() const { abort(); }
bool CCreatureActionBase::IsPreventingQuickAccessItemUsage() const { abort(); }
bool CCreatureActionBase::IsQueuable() const { abort(); }
bool CCreatureActionBase::IsToCauseRecoil() const { abort(); }
bool CCreatureActionBase::IsToEvadeAllHits() const { abort(); }
bool CCreatureActionBase::IsToHaveEmptyHands() const { abort(); }
bool CCreatureActionBase::IsToReplaceItemIfRemoved() const { abort(); }
bool CCreatureActionBase::IsUsingForcedMovement() const { abort(); }
bool CCreatureActionBase::OverrideFaceWithDefault() const { abort(); }
bool CCreatureActionBase::PreventSneaking() const { abort(); }
bool CCreatureActionBase::WaitForMeshToLoad() const { abort(); }
float CCombatActionBase::GetDamageMultiplier() const { abort(); }
float CCombatActionBase::GetFrameUpdateTime() const { abort(); }
float CCombatActionBase::GetIsToFaceTargetCone() const { abort(); }
float CCombatActionBase::GetIsToFaceTargetMinDist() const { abort(); }
float CCombatActionBase::GetTotalTimeSeconds() const { abort(); }
float CCreatureActionBase::GetActionSpeedParameter() const { abort(); }
float CCreatureActionBase::GetActionStartRunningTimeSeconds() const { abort(); }
long CCombatActionBase::GetAnimDelayTime() const { abort(); }
long CCombatActionBase::GetAnimationIndex() const { abort(); }
long CCombatActionBase::GetAnimationTransitionInTime() const { abort(); }
long CCreatureActionBase::GetAnimationTransitionOutTime() const { abort(); }
unsigned long CCombatActionBase::GetAnimExtraFlags() const { abort(); }
void CBaseObject::Validate() const { abort(); }
void CCombatActionBase::FinishAction() { abort(); }
void CCombatActionBase::FrameUpdate() { abort(); }
void CCombatActionBase::InitialiseActionMovement() { abort(); }
void CCombatActionBase::OnAnimationLoaded() { abort(); }
void CCombatActionBase::OnBlowBlocked(bool) { abort(); }
void CCombatActionBase::PerformAction() { abort(); }
void CCombatActionBase::UpdateActionMoveToPos() { abort(); }
void CCombatActionBase::UpdateActionRunningTime() { abort(); }
void CCreatureActionBase::EditUpdate(float) { abort(); }
void CCreatureActionBase::OnFollowUpActionFailedToAdd() { abort(); }
void CCreatureActionBase::OnFrameUpdate(float) { abort(); }
void CCreatureActionBase::SetHitDirection(C3DVector) { abort(); }
void CCreatureActionBase::SetHitPosition(C3DVector) { abort(); }
void CCreatureActionBase::SetHitter(CThing const &) { abort(); }
CWideString::CWideString() {}
CWideString::~CWideString() {}


#if defined(__GNUC__) && !defined(_MSC_VER)
CCreatureActionBase* CCombatAction_GenericStrikeResponseKnockdown::Clone() const { abort(); }
typedef std::pair<const EObjectAugmentationType,float> AugmentationValue;
typedef std::_Rb_tree<EObjectAugmentationType, AugmentationValue, std::_Select1st<AugmentationValue>,std::less<EObjectAugmentationType>,std::allocator<AugmentationValue> > AugmentationTree;
template<> AugmentationTree::const_iterator AugmentationTree::find(const EObjectAugmentationType&) const { abort(); }
#endif
