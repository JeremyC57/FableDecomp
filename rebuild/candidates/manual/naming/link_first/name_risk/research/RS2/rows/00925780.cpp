// CCreatureAction_KrakenHighAttackLoop::CCreatureAction_KrakenHighAttackLoop(CThingCreatureBase*, CThing*, long, bool) -- base CCombatActionBase(owner, thing, 150, CSoundPair()), the two settings, animation "ATTACK_HIGH_LOOP"
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00925780, length 115 bytes (+ int3 padding). Vtable 0x0129107C (RTTI
// `?A0x29922355::CCreatureAction_KrakenHighAttackLoop`: the class lives in an anonymous namespace of the kraken TU).
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase*, CThing*, long, const CSoundPair&) @ 0x00857F30,
// CCharString::CCharString(const char*, long) @ 0x0099EBF0, CCombatActionBase::SetCombatAnimation @ 0x008574D0, CCharString::~CCharString @ 0x0099EAE0.
// Shape: the zeroed sound pair is built by its inline constructor (register-zeroed frame words, landed 0x008CBD50); both settings are
// initialiser-list members (the long at +0x118 is stored before the vtable, the byte at +0x114 after it); the name is a scoped local.
// Leaf: ??0CCreatureAction_KrakenHighAttackLoop@?A0x
// Names: the class is defined in `namespace { }` (RTTI `.?AVCCreatureAction_KrakenHighAttackLoop@?A0x29922355@@`; the
//   name sets hold `??0CCreatureAction_KrakenHighAttackLoop@?A0x...@@QAE@AAVCThingCreatureBase@@AAVCThing@@J_N@Z`, so the
//   owner and thing arrive by reference and every class mangles V). Callee signatures follow the same name sets.
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CCOMBATACTIONBASE_SETCOMBATANIMATION
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;
class CThingCreatureBase;
class CThing;

class CSoundPair {                          // a user constructor makes the 8-byte result return through the hidden pointer
public:
    long FirstSound;
    long LastSound;
    CSoundPair() : FirstSound(0), LastSound(0) { }
};


namespace {

class CCreatureAction_KrakenHighAttackLoop : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();
    virtual void FrameUpdate();
    virtual void FinishAction();
    virtual bool IsUsingAnimationMovement() const;
   // vtable 0x0129107C
public:
    bool m_flag;                            // +0x114 (descriptive: the fourth argument)
    long m_value;                           // +0x118 (descriptive: the third argument)
    CCreatureAction_KrakenHighAttackLoop(CThingCreatureBase& owner, CThing& thing, long value, bool flag);
};

CCreatureAction_KrakenHighAttackLoop::CCreatureAction_KrakenHighAttackLoop(CThingCreatureBase& owner, CThing& thing, long value, bool flag)
    : CCombatActionBase(owner, thing, 150, CSoundPair())
    , m_flag(flag)
    , m_value(value)
{
    {
        CCharString name("ATTACK_HIGH_LOOP", -1);
        SetCombatAnimation(name);
    }
}

}   // namespace
