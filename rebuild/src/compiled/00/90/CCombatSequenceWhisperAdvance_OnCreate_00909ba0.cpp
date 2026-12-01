class CCombatAction;
// CCombatSequenceWhisperAdvance::OnCreate() -- queue strafe-backward, strafe-forward and an interruptable mid attack, then the base OnCreate
// Leaf: ?OnCreate@CCombatSequenceWhisperAdvance@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00909BA0, 272 bytes (incl. int3 padding).
// Callees: operator new 0x00BFEA1A, CCreatureAction_StrafeBackward ctor 0x008BFD60, CCreatureAction_StrafeForward
//          ctor 0x008BFD00, CCombatActionBase ctor 0x00857F30 (inlined InterruptableMidAttack ctor, vtable
//          0x01262EDC from rtti-vtables.tsv), CCountedPointer::Reset 0x00905FD0, AddAction 0x008B0B10,
//          base OnCreate 0x008B0650, operator delete 0x00BFE9BC.
// Shape: the landed VillagerCombo OnCreate (0x00908A20) model: one counted pointer local, three
// `new action(owner +0x1c, target +0x20)` assignments through the out-of-line Reset, each handed to
// AddAction, and the local's destructor inlined at the end. The first two actions (0x114 bytes) have
// out-of-line constructors; the third is CCreatureAction_InterruptableMidAttack (0x118 bytes) whose
// inline ctor forwards to CCombatActionBase(owner, target, 150, CSoundPair()) and stores its vtable; the
// zeroed CSoundPair stores are what keep zero in ebx for the whole body. The engine header
// CCombatSequenceWhisperAdvance.h is a flattened blob, so the sequence is modelled locally. Owner/target are
// read through inline GetCreature()/GetTarget() reference getters (direct `*Creature` reads rotate eax/ecx/edx).
// HP36 (RHP34-3 unit 00905fd0): the row-local SCountBlock / CCountedPointer stand-in (callee ?Reset_00905fd0@CCountedPointer@@QAEXPAX@Z) moved
//   onto engine/CCountedPointer.h's CCountedPointer<CCombatActionBase> with the declaration-only Reset (FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL):
//   the call binds FableWin.pdb ?Reset@?$CCountedPointer@VCCombatActionBase@@@@QAEXPAVCCombatActionBase@@@Z (0x00905FD0, respelled in the same unit);
//   the local is Ego_r.pdb's CCombatAction {CreatureAction} (the landed 0x009068A0 family form), handed to PushAction as itself.
//   The StrafeBackward / StrafeForward ctor declarations take the FableWin.pdb + Ego_r.pdb spelling (CThingCreatureBase&, CThingCreatureBase&)
//   (selves 0x008BFD60 / 0x008BFD00 respelled in the same unit); the target is passed as the same reference.
class CThingCreatureBase;
class CThing;

class CSoundPair { public: long first; long last; CSoundPair() : first(0), last(0) { } };

class CCreatureActionBase { public:
    virtual ~CCreatureActionBase();
    unsigned char nativeFields[0xa4];      // native action base is 0xa8 bytes
};
class CCombatActionBase : public CCreatureActionBase { public:
    virtual ~CCombatActionBase();
    unsigned char nativeCombatFields[0x6c]; // retail combat action base is 0x114 bytes
    CCombatActionBase(CThingCreatureBase& owner, CThing& target, long actionCode, const CSoundPair& sounds); // 0x00857F30
};
class CCreatureAction_StrafeBackward : public CCombatActionBase { public:
    CCreatureAction_StrafeBackward(CThingCreatureBase& owner, CThingCreatureBase& target);   // 0x008BFD60
};
class CCreatureAction_StrafeForward : public CCombatActionBase { public:
    CCreatureAction_StrafeForward(CThingCreatureBase& owner, CThingCreatureBase& target);    // 0x008BFD00
};
class CCreatureAction_InterruptableMidAttack : public CCombatActionBase { public:
    long InterruptTime;                     // +0x114, untouched by this ctor
    virtual ~CCreatureAction_InterruptableMidAttack();
    CCreatureAction_InterruptableMidAttack(CThingCreatureBase& owner, CThing& target)
        : CCombatActionBase(owner, target, 150, CSoundPair()) { }
};

#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL
#include "engine/CCountedPointer.h"
class CCombatAction {                                    // Ego_r.pdb, 8 bytes (the CCountedPointer the sequence queues)
public:
    CCountedPointer<CCombatActionBase> CreatureAction;   // +0x00
};

class CCombatSequenceBase { public:
    void* nativeVptr;
    unsigned char nativePrefix[0x18];
    CThingCreatureBase* Creature;           // +0x1c
    CThing* Target;                         // +0x20
    CThingCreatureBase& GetCreature() const { return *Creature; }
    CThing& GetTarget() const { return *Target; }
    // Naming (NF439 gen, 2026-11-25): callee 0x008B0B10 binds its PDB spelling ?PushAction@CCombatSequenceBase@@IAEXAAVCCombatAction@@@Z (T1 target; was ?AddAction@CCombatSequenceBase@@QAEXABUCCountedPointer@@@Z).
    protected: void PushAction(CCombatAction& action); public:
    void OnCreate();                        // 0x008B0650 (base slot, called directly)
};
struct CCombatSequenceWhisperAdvance : CCombatSequenceBase {
    void OnCreate();
};

void CCombatSequenceWhisperAdvance::OnCreate()
{
    CCombatAction action;
    action.CreatureAction.Reset(new CCreatureAction_StrafeBackward(GetCreature(), reinterpret_cast<CThingCreatureBase&>(GetTarget())));
    CCombatSequenceBase::PushAction(action);
    action.CreatureAction.Reset(new CCreatureAction_StrafeForward(GetCreature(), reinterpret_cast<CThingCreatureBase&>(GetTarget())));
    CCombatSequenceBase::PushAction(action);
    action.CreatureAction.Reset(new CCreatureAction_InterruptableMidAttack(GetCreature(), GetTarget()));
    CCombatSequenceBase::PushAction(action);
    CCombatSequenceBase::OnCreate();
}