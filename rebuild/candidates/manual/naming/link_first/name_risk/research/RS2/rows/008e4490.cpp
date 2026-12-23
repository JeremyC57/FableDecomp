// CCreatureAction_TrollVulnerableOutOf::CCreatureAction_TrollVulnerableOutOf(CThingCreatureBase&) -- base CCombatActionBase(owner, 50, zeroed CSoundPair), own vtable (0x01285F44, rtti-vtables.tsv), then the animation name "VULNERABLE_OUTOF"
// Leaf: ??0CCreatureAction_TrollVulnerableOutOf@@QAE@AAVCThingCreatureBase@@@Z
// Naming (NF541, 2026-11-30): FableWin.pdb (one PDB set: used as proven, owner 2026-11-30; not in Ego_r); the owner is a reference (was a pointer, only dereferenced; R489-3). No engine
//   header declares this constructor (NF533-1). Was ??0CCreatureAction_TrollVulnerableOutOf@@QAE@PAVCThingCreatureBase@@@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008E4490, length 87 bytes.
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) @ 0x00858030,
// CCharString::CCharString(const char*, long) @ 0x0099EBF0 (literal "VULNERABLE_OUTOF"), CCombatActionBase::SetCombatAnimation
// @ 0x008574D0 (manifest label "CTCInGameMenu::SetPDef" is propagated; the landed combat-action shells name it so),
// CCharString::~CCharString @ 0x0099EAE0
// Shape: the sound pair is built zeroed on the stack by its inline constructor (register-zeroed stores before the
// base call), the vtable store sits between the base call and the scoped CCharString (a named local in its own
// block: a bare temporary would reuse the constructor's returned pointer, GOTCHAS), the name is destroyed before
// `this` is returned.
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



class CCreatureAction_TrollVulnerableOutOf : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
 public:             // vtable 0x01285F44; adds no data
    CCreatureAction_TrollVulnerableOutOf(CThingCreatureBase& owner);
};

CCreatureAction_TrollVulnerableOutOf::CCreatureAction_TrollVulnerableOutOf(CThingCreatureBase& owner)
    : CCombatActionBase(owner, 50, CSoundPair())
{
    {
        CCharString name("VULNERABLE_OUTOF");         // conversion-constructor length default (-1), re-addressed with lea
        SetCombatAnimation(name);            // 0x008574D0
    }
}