// CCreatureAction_ReleaseTimeSpell::CCreatureAction_ReleaseTimeSpell(long, CThingCreatureBase*, const CCharString&) -- the level at +0x114, base CCombatActionBase(owner, 145, zeroed CSoundPair), own vtable (0x012840F4), then the animation name is set
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CDFF0, length 80 bytes.
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) @ 0x00858030, CCombatActionBase::SetCombatAnimation @ 0x008574D0.
// Shape: `ret 0Ch`; the first argument is the level (stored after the vtable), the owner is the second, the name the third.
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_SETCOMBATANIMATION
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;
class CThingCreatureBase; class CThing; class CCharString;
class CSoundPair { public:                         // two sound ids, zeroed by the inline constructor (register-zeroed stack stores)
    long FirstSound;
    long LastSound;
    CSoundPair() : FirstSound(0), LastSound(0) { }
};

class CCreatureAction_ReleaseTimeSpell : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Initialise();
    virtual void PerformAction();
    virtual void FinishAction();
    virtual bool IsToCauseRecoil() const;
    virtual bool IsAbleToBeAttacked() const;
    virtual CCreatureActionBase *Clone() const;
 public:   // vtable 0x012840F4
    long m_level;                           // +0x114
    CCreatureAction_ReleaseTimeSpell(long level, CThingCreatureBase* owner, const CCharString& name);
};

CCreatureAction_ReleaseTimeSpell::CCreatureAction_ReleaseTimeSpell(long level, CThingCreatureBase* owner, const CCharString& name)
    : CCombatActionBase(*owner, 145, CSoundPair())
    , m_level(level)
{
    SetCombatAnimation(name);
}