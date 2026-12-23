// CCreatureAction_BuildUpUnholyPowerSpell::CCreatureAction_BuildUpUnholyPowerSpell(CThingCreatureBase&, CCharString) -- base CCombatActionBase(owner, 150, zeroed CSoundPair), own vtable (0x0127EE44), then the by-value animation name is applied
// Leaf: ??0CCreatureAction_BuildUpUnholyPowerSpell@@QAE@AAVCThingCreatureBase@@VCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008BD2E0, length 80 bytes.
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) @ 0x00858030,
// CCombatActionBase::SetCombatAnimation(const CCharString&) @ 0x008574D0, CCharString::~CCharString @ 0x0099EAE0
// Shape: the second argument is a CCharString passed BY VALUE (one dword in the argument area: retail passes its
// address, `lea edx,[esp+14h]`, to the setter and destroys it in place before returning -- __fastcall callee-destroyed
// by-value parameter, hence `ret 8` with a destructor call on the argument slot). No local string is built.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_SETCOMBATANIMATION
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;
class CThingCreatureBase;

class CSoundPair { public:                         // two sound ids, zeroed by the inline constructor (the register-zeroed
    long FirstSound;                        //   stack stores before the base call: an embedded object's inline ctor)
    long LastSound;
    CSoundPair() : FirstSound(0), LastSound(0) { }
};



class CCreatureAction_BuildUpUnholyPowerSpell : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void PerformAction();
    virtual void FinishAction();
    virtual bool IsPlayHitResponse() const;
    virtual CCreatureActionBase *Clone() const;
 public:             // vtable 0x0127EE44; adds no data
    CCreatureAction_BuildUpUnholyPowerSpell(CThingCreatureBase& owner, CCharString animName);   // Ego_r / FableWin signature (reference; plan 3 kit S2_07)
};

CCreatureAction_BuildUpUnholyPowerSpell::CCreatureAction_BuildUpUnholyPowerSpell(CThingCreatureBase& owner, CCharString animName)
    : CCombatActionBase(owner, 150, CSoundPair())
{
    SetCombatAnimation(animName);             // 0x008574D0
}