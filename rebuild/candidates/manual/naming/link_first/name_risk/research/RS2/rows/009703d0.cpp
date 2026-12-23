// CCreatureAction_SummonerChargeSuccess::Initialise() -- set the combat animation "CHARGE_SUCCESS", then the base Initialise
// Leaf: ?Initialise@CCreatureAction_SummonerChargeSuccess@?A0x0ef6cb01@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009703D0, length 51 bytes (+ int3 padding), vtable slot 12 of 0x0129733C
// (RTTI `?A0xe09fd86b::CCreatureAction_SummonerChargeSuccess`; FableWin.pdb ?Initialise@CCreatureAction_SummonerChargeSuccess@?A0x0ef6cb01@@UAEXXZ).
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0 (literal 0x01297480 "CHARGE_SUCCESS"),
// CCombatActionBase::SetCombatAnimation(const CCharString&) @ 0x008574D0 (FableWin.pdb ?SetCombatAnimation@CCombatActionBase@@QAEXABVCCharString@@@Z;
// manifest "SetPDef" is propagated), CCharString::~CCharString @ 0x0099EAE0, CCombatActionBase::Initialise @ 0x00857520 (last).
// Shape: the scoped name string lives in the `push ecx` frame word; `this` is held in esi across the three calls.
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CCOMBATACTIONBASE_SETCOMBATANIMATION
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "fable_string.h"
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;

namespace {
struct CCreatureAction_SummonerChargeSuccess : CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
private:
    virtual CCreatureActionBase *Clone() const;
public:
    virtual bool IsKnockdownStrike() const;
    virtual bool IsBlockable() const;
    virtual void Initialise();
    virtual bool IsToFaceTargetAtStart() const;
   // vtable 0x0129733C, sizeof 0x114
    
};
void CCreatureAction_SummonerChargeSuccess::Initialise()
{
    {
        CCharString name("CHARGE_SUCCESS", -1);
        SetCombatAnimation(name);
    }
    CCombatActionBase::Initialise();
}
}
