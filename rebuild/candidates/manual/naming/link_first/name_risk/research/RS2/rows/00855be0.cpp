// CCreatureAction_StartBlocking::CCreatureAction_StartBlocking(CThingCreatureBase&) -- base CCombatActionBase(owner, 100, zeroed CSoundPair), own vtable (0x012761CC, rtti-vtables.tsv), then the animation name "BLOCK_START"
// Leaf: ??0CCreatureAction_StartBlocking@@QAE@AAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00855BE0, length 96 bytes.
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) @ 0x00858030,
// CCharString::CCharString(const char*, long) @ 0x0099EBF0 (literal "BLOCK_START"), CCombatActionBase::SetCombatAnimation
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



class CCreatureAction_StartBlocking : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Initialise();
    virtual bool IsOverrideableByActionOfSamePriority() const;
    virtual void FinishAction();
    virtual void FrameUpdate();
    virtual long GetAnimationTransitionInTime() const;
    virtual CCreatureActionBase *Clone() const;
 public:             // vtable 0x012761CC; adds no data
    CCreatureAction_StartBlocking(CThingCreatureBase& owner);
};

CCreatureAction_StartBlocking::CCreatureAction_StartBlocking(CThingCreatureBase& owner)
    : CCombatActionBase(owner, 100, CSoundPair())
{
    {
        CCharString name("BLOCK_START");         // conversion-constructor length default (-1), re-addressed with lea
        SetCombatAnimation(name);            // 0x008574D0
    }
}