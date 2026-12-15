// CAIStateGroup_TrollBase::ThrowRocks() -- post a CCreatureAction_TrollThrowProjectile at the enemy through a brain
// NF86 (round 7, q11115): the local CCountBlock / CCountedPointer stand-in is replaced by the shared engine/CCountedPointer.h (Reset declared
//   only: FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL), so the call at 0x00668D90 binds the explicit instantiation NF83 landed there,
//   ?Reset@?$CCountedPointer@VCCreatureActionBase@@@@QAEXPAVCCreatureActionBase@@@Z (was ?Reset@CCountedPointer@@QAEXPAX@Z); the local Clone() returns CCreatureActionBase* (its PDB type).
// Leaf: ?ThrowRocks@CAIStateGroup_TrollBase@@IAE?AW4EAIActionReturn@@XZ
// Name fix (PLAN3 S2_STX, Ego_r.pdb / FableWin.pdb ??0CCreatureAction_TrollThrowProjectile@@QAE@AAVCThingCreatureBase@@0@Z): the callee constructor 0x008C7400 takes
//   (CThingCreatureBase& owner, CThingCreatureBase& target), as 0x00907E00 already binds it; the row passes the same pointers, so the bytes are unchanged.
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// output (flag 8), yield once, and count a shot when the creature is now performing a different action. Returns 2
// (thrown) or 4 (still going).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0094DC40, length 255 bytes.
// Callees: CThingCreatureBase::IsPerformingAnyAction @ 0x006622A0 (x2), CCreatureActionBase::GetActionID @ 0x00692620
// (x2, the creature's +0x100 current action), CBrainOutput::CBrainOutput @ 0x00835620, CBaseIntelligentPointer::
// GetPItem @ 0x00A01B50 (PEnemy), CCreatureAction_TrollThrowProjectile(CThingCreatureBase*, CThing*) @ 0x008C7400,
// the action's virtual slot 11 (+0x2c, a counted clone), CCountedPointer::Reset @ 0x00668D90, ~CBaseIntelligentPointer
// @ 0x00A01C10 (the action's projectile pointer, the output's target), ~CCombatActionBase @ 0x0062E900,
// CAIBrain::SetOutput @ 0x0088B8F0, the brain's virtual slot 2 (+0x08, yield), operator delete @ 0x00BFE9BC.
// Shape: the landed AIAction_CombatPerformActionAndWait (0x0097DA40) brain-output model inlined here: the output is
// a function-scope local (its implicit destructor runs on return), the action a temporary passed by pointer to an
// inline SetPerformAction (so Clone is a virtual call on the constructor's returned this; implicit destructor:
// projectile pointer, then the combat-action base); the creature is a named local read before PEnemy.
class CThing;
class CThingCreatureBase;
#include "engine/C3DVector.h"

class CBaseObject;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"

#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL
#include "engine/CCountedPointer.h"                // NF86: CCountedPointer<T> {Data, Info}; Reset(T*) out of line (0x00668D90)
class CCreatureActionBase;
class CBrainOutput { public:                               // 0x48 bytes
    unsigned long Flags;                            // +0x00 (8: perform action)
    unsigned char _pad04[0x20 - 0x04];
    CCountedPointer<CCreatureActionBase> PAction;   // +0x20
    unsigned char _pad28[0x40 - 0x28];
    CBaseIntelligentPointer PTarget;                // +0x40 CIntelligentPointer<const CThing>
    CBrainOutput();                                 // 0x00835620
};
class CCombatActionBase;
// post an action in a brain output (flag 8) -- the action arrives by pointer, so its clone is a real virtual call
inline void SetPerformAction(CBrainOutput& output, CCombatActionBase* action);

class CCombatActionBase { public:                          // retail sizeof 0x114
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10();
    virtual CCreatureActionBase* Clone() const;                    // slot 11 (+0x2c, a counted copy of itself)
    unsigned char _body[0x114 - 4];
    virtual ~CCombatActionBase();                           // 0x0062E900
};
struct CIntelligentPointerProjectile : CBaseIntelligentPointer {   // CIntelligentPointer<CThing>
    virtual void v00();
};
class CCreatureAction_TrollThrowProjectile : public CCombatActionBase { public:  // retail sizeof 0x130
    CIntelligentPointerProjectile PProjectile;      // +0x114
    C3DVector TargetPos;                            // +0x11c
    bool TargetIsPosition;                          // +0x128
    long ThrowFrame;                                // +0x12c
    CCreatureAction_TrollThrowProjectile(CThingCreatureBase& owner, CThingCreatureBase& target);   // 0x008C7400
};

inline void SetPerformAction(CBrainOutput& output, CCombatActionBase* action)
{
    output.Flags |= 8;
    output.PAction.Reset(action->Clone());
}

class CCreatureActionBase { public:
    long GetActionID() const;                       // 0x00692620
};
class CThingCreatureBase { public:
    unsigned char _pad[0x100];
    CCreatureActionBase* CurrentAction;             // +0x100
    bool IsPerformingAnyAction() const;                   // 0x006622A0
};

class CAIBrain { public:
    virtual void v00(); virtual void v01();
    virtual bool SuspendSuspendableProcess();                           // slot 2 (+0x08) 0x00A44840 ?SuspendSuspendableProcess@CSuspendableProcessMicrothread@@UAE_NXZ (Ego_r.pdb + FableWin.pdb, inherited; was the stand-in Yield; name-fix 2026-11-12)
    unsigned char _pad04[0x18 - 0x04];
    CThingCreatureBase* Creature;                   // +0x18
    void SetOutput(const CBrainOutput& output);  // 0x0088B8F0 ?SetOutput@CAIBrain@@QAEXABVCBrainOutput@@@Z (Ego_r.pdb + FableWin.pdb; was the stand-in SetOutput; name-fix 2026-11-12)
};

class CAIStateGroupBase { public:
    virtual void v00();
    CAIBrain* PBrain;                               // +0x04
    unsigned char _pad08[0x0c];                     // +0x08
};
enum EAIActionReturn;                              // MS forward enum (Ego_r ?ThrowRocks@CAIStateGroup_TrollBase@@IAE?AW4EAIActionReturn@@XZ)
struct CAIStateGroup_TrollBase : CAIStateGroupBase {
    CBaseIntelligentPointer PEnemy;                 // +0x14 CIntelligentPointer<CThingCreatureBase>
    long EnemyKnockDownFrame;                       // +0x1c
    long ShotCounter;                               // +0x20
protected:
    EAIActionReturn ThrowRocks();
};

EAIActionReturn CAIStateGroup_TrollBase::ThrowRocks()
{
    long result = 4;
    long previousAction = 0;
    if (PBrain->Creature->IsPerformingAnyAction())
        previousAction = PBrain->Creature->CurrentAction->GetActionID();
    CBrainOutput output;
    CThingCreatureBase* creature = PBrain->Creature;
    SetPerformAction(output, &CCreatureAction_TrollThrowProjectile(*creature, *reinterpret_cast<CThingCreatureBase*>(PEnemy.GetPItem())));
    PBrain->SetOutput(output);
    PBrain->SuspendSuspendableProcess();
    if (PBrain->Creature->IsPerformingAnyAction() && PBrain->Creature->CurrentAction->GetActionID() != previousAction) {
        ++ShotCounter;
        result = 2;
    }
    return (EAIActionReturn)result;
}