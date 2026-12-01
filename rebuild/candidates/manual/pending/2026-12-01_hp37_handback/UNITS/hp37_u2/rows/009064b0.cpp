class CCombatAction;
// CCombatSequence_NonInterruptableBoxStrafe::OnCreate() -- queue the box strafe: strafe backward, diagonal back-right, diagonal back-left, strafe backward, then a combat idle (code 50, no sounds) through AddAction, then the base OnCreate; the counted-pointer temporary is released inline
// Leaf: ?OnCreate@CCombatSequence_NonInterruptableBoxStrafe@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009064B0, 382 bytes (384 with padding).
// Callees: operator new 0x00BFEA1A (0x114 bytes each); the out-of-line action ctors (owner, target)
//          CCreatureAction_StrafeBackward 0x008BFD60, CCreatureAction_DiagonalStrafeBR 0x008BFCA0,
//          CCreatureAction_DiagonalStrafeBL 0x008BFC40 (all three catalogued as "CCombatAction_GenericResponseToDrain";
//          the vtables they store, 0x0127FDCC / 0x0127FB3C / 0x0127F9F4, name the classes); CCombatActionBase(
//          CThingCreatureBase*, CThing*, long, const CSoundPair&) 0x00857F30 for the inline CCreatureAction_CombatIdle
//          (vtable 0x012632B4); the counted pointer's Reset 0x00905FD0; CCombatSequenceBase::AddAction 0x008B0B10 and
//          OnCreate 0x008B0650; operator delete 0x00BFE9BC.
//
// Shape: the landed WhisperAdvance OnCreate model (0x00909BA0): one counted pointer assigned five times through
// Reset, owner/target read through inline reference getters and passed by reference (with by-pointer ctors the
// AddAction `lea` stays in eax instead of rotating eax/ecx/edx); edi is only saved for the inline CombatIdle.
// Layout: local model (engine/CCombatSequence_NonInterruptableBoxStrafe.h is a flattened base blob);
// CCombatSequenceBase owner +0x1c / target +0x20 as the landed family.
// HP36 (RHP34-3 unit 00905fd0): the row-local SCountBlock / CCountedPointer stand-in (callee ?Reset_00905fd0@CCountedPointer@@QAEXPAX@Z) moved
//   onto engine/CCountedPointer.h's CCountedPointer<CCombatActionBase> with the declaration-only Reset (FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL):
//   the call binds FableWin.pdb ?Reset@?$CCountedPointer@VCCombatActionBase@@@@QAEXPAVCCombatActionBase@@@Z (0x00905FD0, respelled in the same unit);
//   the local is Ego_r.pdb's CCombatAction {CreatureAction} (the landed 0x009068A0 family form), handed to PushAction as itself.
//   The StrafeBackward / DiagonalStrafeBR / DiagonalStrafeBL ctor declarations take the FableWin.pdb + Ego_r.pdb spelling (CThingCreatureBase&,
//   CThingCreatureBase&) (selves 0x008BFD60 / 0x008BFCA0 / 0x008BFC40 respelled in the same unit); the target is passed as the same reference.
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
class CCreatureAction_StrafeBackward : public CCombatActionBase { public:   // vtable 0x0127FDCC
    CCreatureAction_StrafeBackward(CThingCreatureBase& owner, CThingCreatureBase& target);   // 0x008BFD60
};
class CCreatureAction_DiagonalStrafeBR : public CCombatActionBase { public:   // vtable 0x0127FB3C
    CCreatureAction_DiagonalStrafeBR(CThingCreatureBase& owner, CThingCreatureBase& target);  // 0x008BFCA0
};
class CCreatureAction_DiagonalStrafeBL : public CCombatActionBase { public:   // vtable 0x0127F9F4
    CCreatureAction_DiagonalStrafeBL(CThingCreatureBase& owner, CThingCreatureBase& target);  // 0x008BFC40
};
class CCreatureAction_CombatIdle : public CCombatActionBase { public:         // vtable 0x012632B4, 0x114 bytes
    virtual ~CCreatureAction_CombatIdle();
    CCreatureAction_CombatIdle(CThingCreatureBase& owner, CThing& target)
        : CCombatActionBase(owner, target, 50, CSoundPair()) { }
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
struct CCombatSequence_NonInterruptableBoxStrafe : CCombatSequenceBase {
    void OnCreate();
};

void CCombatSequence_NonInterruptableBoxStrafe::OnCreate()
{
    CCombatAction action;
    action.CreatureAction.Reset(new CCreatureAction_StrafeBackward(GetCreature(), reinterpret_cast<CThingCreatureBase&>(GetTarget())));
    CCombatSequenceBase::PushAction(action);
    action.CreatureAction.Reset(new CCreatureAction_DiagonalStrafeBR(GetCreature(), reinterpret_cast<CThingCreatureBase&>(GetTarget())));
    CCombatSequenceBase::PushAction(action);
    action.CreatureAction.Reset(new CCreatureAction_DiagonalStrafeBL(GetCreature(), reinterpret_cast<CThingCreatureBase&>(GetTarget())));
    CCombatSequenceBase::PushAction(action);
    action.CreatureAction.Reset(new CCreatureAction_StrafeBackward(GetCreature(), reinterpret_cast<CThingCreatureBase&>(GetTarget())));
    CCombatSequenceBase::PushAction(action);
    action.CreatureAction.Reset(new CCreatureAction_CombatIdle(GetCreature(), GetTarget()));
    CCombatSequenceBase::PushAction(action);
    CCombatSequenceBase::OnCreate();
}