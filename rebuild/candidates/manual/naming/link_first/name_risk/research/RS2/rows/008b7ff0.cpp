// CCreatureAction_PlayCombatAnimation::CCreatureAction_PlayCombatAnimation(CThingCreatureBase*, const CCharString&, bool) -- base CCombatActionBase(owner, 50, zeroed CSoundPair), own vtable (0x0127A604), the three flags at +0x114..+0x116 (the middle one from the argument), then the animation name is set
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008B7FF0, length 96 bytes.
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) @ 0x00858030, CCombatActionBase::SetCombatAnimation @ 0x008574D0.
// Shape: `ret 0Ch`; the zero register (ebx) that built the sound pair also clears the two outer flags, the argument byte lands between them.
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

class CCreatureAction_PlayCombatAnimation : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual bool IsToFaceTarget() const;
    virtual bool IsMovementUsingPhysics() const;
    virtual bool IsAlwaysUseAnimationMovement() const;
 public:   // vtable 0x0127A604
    unsigned char m_looping;                // +0x114
    unsigned char m_flag;                   // +0x115 (argument)
    unsigned char m_started;                // +0x116
    CCreatureAction_PlayCombatAnimation(CThingCreatureBase& owner, const CCharString& name, bool flag);
};

CCreatureAction_PlayCombatAnimation::CCreatureAction_PlayCombatAnimation(CThingCreatureBase& owner, const CCharString& name, bool flag)
    : CCombatActionBase(owner, 50, CSoundPair())
    , m_looping(0)
    , m_flag(flag)
    , m_started(0)
{
    SetCombatAnimation(name);
}