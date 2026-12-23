// CCreatureAction_WaspQueenLashOutAttack::CCreatureAction_WaspQueenLashOutAttack(CThingCreatureBase&, CThing&) -- combat action on a target: base CCombatActionBase(owner, target, 250, GetSoundPair(owner, null name)), then its own vtable
// Leaf: ??0CCreatureAction_WaspQueenLashOutAttack@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0095CAC0, 84 bytes (96 with int3 padding), thiscall `ret 8`.
// Identity (proven): CCreatureAction_WaspQueenLashOutAttack::CCreatureAction_WaspQueenLashOutAttack; evidence: the body stores vtable 0x0129504C, whose RTTI is .?AVCCreatureAction_WaspQueenLashOutAttack@@; the
//   two-reference constructor ??0CCreatureAction_WaspQueenLashOutAttack@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z is in FableWin.pdb (the class's other constructor is the copy constructor).
// Label: the manifest's "CCreatureAction_DragonRoar" is propagated across family H030 (seven combat-action constructors that differ only
//   in the vtable and the action code (250 here, 150 in the others)).
// Callees: CCharString::CCharString(const char*, long) 0x0099EBF0, GetSoundPair (__fastcall) 0x008561A0,
//   CCombatActionBase::CCombatActionBase(CThingCreatureBase&, CThing&, long, const CSoundPair&) 0x00857F30 (FableWin.pdb
//   ??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@AAVCThing@@JABVCSoundPair@@@Z), CCharString::~CCharString 0x0099EAE0.
// Shape: the landed CCreatureAction_MidAttack360 0x0090A700 model with the sound name a null pointer converted implicitly
//   (`push -1 ; push 0`, as the landed CCreatureAction_NymphSummonOutOf 0x008CA600); the 8-byte CSoundPair comes back through
//   the hidden pointer, the string temporary dies after the base constructor, then the vtable store.
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CThing.h"
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;
class CThingCreatureBase : public CThing { };

class CSoundPair { public:                       // a user constructor makes the 8-byte result return through the hidden pointer
    long m_first;
    long m_second;
    CSoundPair() : m_first(0), m_second(0) { }
};



class CCreatureAction_WaspQueenLashOutAttack : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual bool IsToRetainSafeDistance() const;
    virtual bool IsToFaceTargetAtStart() const;
    virtual bool IsBlockable() const;
    virtual bool IsKnockdownStrike() const;
    virtual void Initialise();
    virtual void FinishAction();
    virtual bool IsMovementUsingPhysics() const;

public:
    CCreatureAction_WaspQueenLashOutAttack(CThingCreatureBase& owner, CThing& target);
};

CCreatureAction_WaspQueenLashOutAttack::CCreatureAction_WaspQueenLashOutAttack(CThingCreatureBase& owner, CThing& target)
    : CCombatActionBase(owner, target, 250, GetSoundPair(owner, (const char*)0))
{
}