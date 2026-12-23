// CCreatureAction_ReleaseAndLoopDivineWrathSpell::CCreatureAction_ReleaseAndLoopDivineWrathSpell(CThingCreatureBase&) -- builds the "ST_RELEASE_LOOP_DIVINE_WRATH" name, runs the inlined base CCreatureAction_BuildUpDivineWrathSpell(owner, name) (CCombatActionBase(owner, 150, zeroed CSoundPair), vtable 0x0127E8D4, SetAnimationName), destroys the name, installs this class's vtable (0x0127EB7C)
// Leaf: ??0CCreatureAction_ReleaseAndLoopDivineWrathSpell@@QAE@AAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008BD220, length 94 bytes.
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0, CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) @ 0x00858030, CCombatActionBase::SetCombatAnimation @ 0x008574D0, CCharString::~CCharString @ 0x0099EAE0.
// Shape: the name comes from an inline helper returning it by value (built into the frame before the base call, address re-derived for SetAnimationName, destroyed after it); the two vtable stores bracket the inlined intermediate body. Class names from rtti-vtables.tsv.
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_SETCOMBATANIMATION
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "fable_string.h"
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;
class CThingCreatureBase; class CThing;
class CSoundPair { public:                         // two sound ids, zeroed by the inline constructor (register-zeroed stack stores)
    long FirstSound;
    long LastSound;
    CSoundPair() : FirstSound(0), LastSound(0) { }
};

static inline CCharString AnimationName() { return CCharString("ST_RELEASE_LOOP_DIVINE_WRATH", -1); }   // the name built by value before anything else
class CCreatureAction_BuildUpDivineWrathSpell : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void PerformAction();
    virtual void FinishAction();
    virtual bool IsPlayHitResponse() const;
    virtual CCreatureActionBase *Clone() const;
 public:   // vtable 0x0127E8D4: the build-up action takes its animation name from the derived class
    CCreatureAction_BuildUpDivineWrathSpell(CThingCreatureBase* owner, const CCharString& name)
        : CCombatActionBase(*owner, 150, CSoundPair())
    {
        SetCombatAnimation(name);
    }
};

class CCreatureAction_ReleaseAndLoopDivineWrathSpell : public CCreatureAction_BuildUpDivineWrathSpell {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void PerformAction();
    virtual CCreatureActionBase *Clone() const;
    virtual bool IsToEvadeAllHits() const;
    virtual bool IsToCauseRecoil() const;
    virtual bool IsAbleToBeAttacked() const;
    virtual bool IsPlayHitResponse() const;
 public:   // vtable 0x0127EB7C
    CCreatureAction_ReleaseAndLoopDivineWrathSpell(CThingCreatureBase& owner);   // Ego_r / FableWin signature (reference; plan 3 kit S2_07)
};

CCreatureAction_ReleaseAndLoopDivineWrathSpell::CCreatureAction_ReleaseAndLoopDivineWrathSpell(CThingCreatureBase& owner)
    : CCreatureAction_BuildUpDivineWrathSpell(&owner, AnimationName())
{
}