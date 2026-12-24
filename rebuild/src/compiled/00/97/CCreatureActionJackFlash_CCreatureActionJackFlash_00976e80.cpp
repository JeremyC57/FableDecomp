// CCreatureAction_JackFlash::CCreatureAction_JackFlash(CThingCreatureBase& owner, CThingCreatureBase& target) -- base CCombatActionBase(owner, thing, 250, GetSoundPair(owner, SWORD_SWING)), then the combat animation ST_STRIKE_LIGHT_INTO through SetCombatAnimation @ 0x008574D0
// Leaf: ??0CCreatureAction_JackFlash@@QAE@AAVCThingCreatureBase@@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00976E80, oracle length 124 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  sub esp,0Ch ; push esi ; push edi ; push -1 ; mov esi,ecx ; push offset "SWORD_SWING" ; lea ecx,[esp+10h] ; call CCharString::CCharString ; mov edi,[owner] ; lea eax,[esp+8] ; push eax ; mov edx,edi ; lea ecx,[esp+10h] ; call GetSoundPair ; mov ecx,[thing] ; push eax ; push 0xfa ; push ecx ; push edi ; mov ecx,esi ; call CCombatActionBase::CCombatActionBase ; lea ecx,[esp+8] ; call CCharString::~CCharString ; push -1 ; push offset lit2 ; lea ecx,[esp+20h] ; mov dword ptr [esi],offset vftable ; call CCharString::CCharString ; lea edx,[esp+18h] ; push edx ; mov ecx,esi ; call setter ; lea ecx,[esp+18h] ; call CCharString::~CCharString ; pop edi ; mov eax,esi ; pop esi ; add esp,0Ch ; ret 8
// Two-argument combat-action constructor whose sound pair comes from the __fastcall
// GetSoundPair @ 0x008561A0: the name literal converts implicitly to a CCharString temporary
// (re-addressed with `lea`, GOTCHAS), the 8-byte CSoundPair result lands in a frame temporary
// through the hidden pointer in ecx and is handed by reference to the base constructor
// @ 0x00857F30 with the action code 250 (0xfa); the string temporary dies after the base
// constructor, then this class's vtable (0x01297744, rtti-vtables.tsv) is stored and a scoped CCharString passed to the setter @ 0x008574D0 (its manifest label is propagated).
// One of 10 bodies of this shape.
// Names (2026-11-10, chunk 897 queue land1011j): FableWin.pdb ??0CCreatureAction_JackFlash@@QAE@AAVCThingCreatureBase@@0@Z takes
//   two CThingCreatureBase& (was modelled as (CThingCreatureBase*, CThing*)); the base ctor, GetSoundPair and SetCombatAnimation
//   now carry their PDB spellings, as the landed sibling JackFall 0x00977320 binds them.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCreatureActionBase.h"
class C3DVector; class CCharString; class CCreatureActionBase; class CTCWeaponTrail;
class CThing { };
class CThingCreatureBase : public CThing { };


class CSoundPair { public:                       // a user constructor makes the 8-byte result return through the hidden pointer (a POD would ride in edx:eax)
    long FirstSound;
    long LastSound;
    CSoundPair() : FirstSound(0), LastSound(0) { }
};

class CCombatActionBase : public CCreatureActionBase {
public:
    virtual ~CCombatActionBase();   // 0x0062E900, called by the deleting destructors of the derived classes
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
public:
    CCombatActionBase(CThingCreatureBase& creature, CThing& thing, long actionCode, const CSoundPair& sound);   // 0x00857F30
    void SetCombatAnimation(const CCharString& name);   // 0x008574D0
protected:
    static CSoundPair __fastcall GetSoundPair(const CThingCreatureBase& creature, const CCharString& name);   // 0x008561A0
};

class CCreatureAction_JackFlash : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual bool IsToEvadeAllHits() const;
    virtual void FinishAction();
    virtual bool IsToFaceTarget() const;
public:
    CCreatureAction_JackFlash(CThingCreatureBase& owner, CThingCreatureBase& target);
};

CCreatureAction_JackFlash::CCreatureAction_JackFlash(CThingCreatureBase& owner, CThingCreatureBase& target)
    : CCombatActionBase(owner, target, 250, GetSoundPair(owner, "SWORD_SWING"))
{
    {
        CCharString name("ST_STRIKE_LIGHT_INTO", -1);      // scoped named local (a bare temporary would reuse eax, GOTCHAS)
        SetCombatAnimation(name);          // 0x008574D0
    }
}
