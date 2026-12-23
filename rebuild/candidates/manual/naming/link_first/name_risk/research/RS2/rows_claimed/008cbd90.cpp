// CCreatureAction_SummonerLightningOrbInto::CCreatureAction_SummonerLightningOrbInto(CThingCreatureBase*, CThing*) -- base CCombatActionBase(owner, thing, 150, zeroed CSoundPair), own vtable, an empty orb pointer, then the name "LIGHTNING_ORB_INTO" through the setter
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CBD90, length 116 bytes (+ int3 padding).
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase*, CThing*, long, const CSoundPair&) @ 0x00857F30, CBaseIntelligentPointer::CBaseIntelligentPointer
// @ 0x00A01B10 (the member at +0x114; the inline CIntelligentPointer constructor then stores vtable 0x01238C6C), CCharString::CCharString(const char*, long)
// @ 0x0099EBF0 (literal 0x012830D0 "LIGHTNING_ORB_INTO"), CCombatActionBase::SetCombatAnimation(const CCharString&) @ 0x008574D0 (landed naming; the manifest
// "CTCInGameMenu::SetPDef" label is propagated), CCharString::~CCharString @ 0x0099EAE0. Own vtable 0x012830EC (rtti-vtables.tsv).
// Shape: `ret 8`; the landed 0x008CBCF0 constructor shape (sound-pair temporary zeroed from eax, a scoped named CCharString in the 8-byte frame)
// plus the default-constructed intelligent pointer member, whose vtable store is scheduled after the string constructor's pushes.
// The PDB header (CCreatureAction_SummonerLightningOrbInto.h) flattens the base; modelled locally (CCombatActionBase is 0x114 bytes in retail).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "fable_string.h"
#include "engine/CCreatureActionBase.h"
class C3DVector; class CCharString; class CCreatureActionBase; class CTCWeaponTrail;
class CThingCreatureBase;
class CThing;
class CSoundPair { public:
    long m_first;
    long m_second;
    CSoundPair() : m_first(0), m_second(0) { }
};
class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"

class CCombatActionBase : public CCreatureActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void FrameUpdate();
    virtual void UpdateActionRunningTime();
    virtual float GetFrameUpdateTime() const;
    virtual void PerformAction();
    virtual void Initialise();
    virtual long GetAnimationIndex() const;
    virtual float GetTotalTimeSeconds() const;
    virtual long GetAnimationTransitionInTime() const;
    virtual long GetAnimDelayTime() const;
    virtual bool AllowsCombinationAnims() const;
    virtual bool IsActionReadyForInterruption() const;
    virtual bool IsActionReadyForInterruptionByMovement(const C3DVector &) const;
    virtual unsigned long GetAnimExtraFlags() const;
    virtual void OnBlowBlocked(bool);
    virtual C3DVector GetNextPos() const;
    virtual bool IsStrikeAction() const;
    virtual bool IsStrikeEvent(long) const;
    virtual bool IsStrikeEventActive() const;
    virtual bool IsStrikeEventFinishedBeingActive() const;
    virtual bool IsToUseRotationInAnimation() const;
    virtual bool IsToAlignWithGroundNormal() const;
    virtual bool IsToFaceTarget() const;
    virtual bool IsToFaceTargetAtStart() const;
    virtual C3DVector GetActionMovementVector() const;
    virtual bool IsToPerformActionOnStrike() const;
    virtual bool IsToHitProneThings() const;
    virtual float GetIsToFaceTargetCone() const;
    virtual float GetIsToFaceTargetMinDist() const;
    virtual CCharString GetStrikeEventHelperName() const;
    virtual float GetDamageMultiplier() const;
protected:
    virtual CCreatureActionBase *Clone() const;
    virtual void UpdateActionMoveToPos();
    virtual bool IsVitalStrike() const;
    virtual bool IsKnockdownStrike() const;
    virtual bool IsBlockCounter() const;
    virtual bool IsMeleeFlourish() const;
    virtual bool IsDecapitatingAttack() const;
    virtual bool IsBlockable() const;
    virtual bool IsUsingAnimationMovement() const;
    virtual bool IsMovementUsingPhysics() const;
    virtual void InitialiseActionMovement();
    virtual void FinishAction();
    virtual CTCWeaponTrail *GetWeaponTrailUsedInStrikeAction(long &) const;
    virtual bool IsActionWithStrikeEventHelperName() const;
    virtual void OnAnimationLoaded();
 public:                  // retail sizeof 0x114
    unsigned char _body[0x6c];
    CCombatActionBase(CThingCreatureBase* owner, CThing* thing, long actionCode, const CSoundPair& sound);   // 0x00857F30
public:
    void SetCombatAnimation(const CCharString&);   // 0x008574D0
};
class CCreatureAction_SummonerLightningOrbInto : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void PerformAction();
    virtual void FinishAction();
    virtual void FrameUpdate();
 public:   // vtable 0x012830EC
    CIntelligentPointer<CThing> POrb;               // +0x114 CIntelligentPointer<CThing>
    CCreatureAction_SummonerLightningOrbInto(CThingCreatureBase& owner, CThing& thing);
};

CCreatureAction_SummonerLightningOrbInto::CCreatureAction_SummonerLightningOrbInto(CThingCreatureBase& owner, CThing& thing)
    : CCombatActionBase(&owner, &thing, 150, CSoundPair())
{
    {
        CCharString name("LIGHTNING_ORB_INTO", -1);   // scoped named local (a bare temporary would reuse eax, GOTCHAS)
        SetCombatAnimation(name);
    }
}