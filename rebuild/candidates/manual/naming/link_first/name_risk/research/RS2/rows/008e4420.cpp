// CCreatureAction_TrollVulnerableInto::CCreatureAction_TrollVulnerableInto(CThingCreatureBase&) -- base CCombatActionBase(owner, 250, zeroed CSoundPair), own vtable (0x01285DEC, rtti-vtables.tsv), then the animation name "VULNERABLE_INTO"
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008E4420, length 90 bytes.
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) @ 0x00858030,
// CCharString::CCharString(const char*, long) @ 0x0099EBF0 (literal "VULNERABLE_INTO"), CCombatActionBase::SetCombatAnimation
// @ 0x008574D0 (manifest label "CTCInGameMenu::SetPDef" is propagated; the landed combat-action shells name it so),
// CCharString::~CCharString @ 0x0099EAE0
// Shape: the sound pair is built zeroed on the stack by its inline constructor (register-zeroed stores before the
// base call), the vtable store sits between the base call and the scoped CCharString (a named local in its own
// block: a bare temporary would reuse the constructor's returned pointer, GOTCHAS), the name is destroyed before
// `this` is returned.
// Naming (NF459, r454b): the constructor takes `CThingCreatureBase&`, ??0CCreatureAction_TrollVulnerableInto@@QAE@AAVCThingCreatureBase@@@Z as FableWin.pdb (Ego_r inlines it: a best guess, BEST_GUESS.tsv) spell it (was ??0CCreatureAction_TrollVulnerableInto@@QAE@PAVCThingCreatureBase@@@Z); a reference passes the same pointer, so the object is unchanged.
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



class CCreatureAction_TrollVulnerableInto : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
 public:             // vtable 0x01285DEC; adds no data
    CCreatureAction_TrollVulnerableInto(CThingCreatureBase& owner);
};

CCreatureAction_TrollVulnerableInto::CCreatureAction_TrollVulnerableInto(CThingCreatureBase& owner)
    : CCombatActionBase(owner, 250, CSoundPair())
{
    {
        CCharString name("VULNERABLE_INTO");         // conversion-constructor length default (-1), re-addressed with lea
        SetCombatAnimation(name);            // 0x008574D0
    }
}