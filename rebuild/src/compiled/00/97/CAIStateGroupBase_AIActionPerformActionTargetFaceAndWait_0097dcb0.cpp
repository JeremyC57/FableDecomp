// CAIStateGroupBase::AIAction_PerformActionTargetFaceAndWait(const CCreatureActionBase&, CIntelligentPointer<const CThing>, bool) -- post the action, then while the creature is still performing it (and the target lives, and, if asked, the action was not replaced) keep facing the target (look flags 0x11) one brain tick at a time; 1 when stopping, else 2
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0097DCB0, 688 bytes (`ret 10h`, aligned frame).
//   ?AIAction_PerformActionTargetFaceAndWait@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@ABVCCreatureActionBase@@V?$CIntelligentPointer@$$CBVCThing@@@@_N@Z
// Leaf: ?AIAction_PerformActionTargetFaceAndWait@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@ABVCCreatureActionBase@@V?$CIntelligentPointer@$$CBVCThing@@@@_N@Z
// Callees: IsStopping 0x008FD010, CCreatureActionBase::GetActionID 0x00692620, CBrainOutput::CBrainOutput 0x00835620 (the
//   first output only), the action's virtual slot 11 (+0x2c, Clone), CCountedPointer<CCreatureActionBase>::operator=(T*)
//   0x00668D90, CAIBrain::SetOutput 0x0088B8F0, the brain's virtual slot 2 (+8, yield),
//   CThingCreatureBase::IsPerformingAnyAction 0x006622A0, CBaseIntelligentPointer GetPItem 0x00A01B50 / ctor 0x00A01B10 /
//   SetPItem 0x00A01B90 / dtor 0x00A01C10, operator delete 0x00BFE9BC.
// Layout: the landed AIAction_PerformActionTargetFace 0x0097DF60 model (CBrainOutput per Ego_r.pdb: Types +0, LookFlags +4,
//   PAction +0x20, LookAtThing +0x40); brain creature +0x18, creature CurrentAction +0x100 (landed 0x0097DB70).
// Shape: natural code; the CBrainOutput ctor is plain inline and VC7.1 itself calls it out of line for the first output
//   and inlines it for the per-tick look output; the counted-pointer assignment from Clone() is the out-of-line operator=.
// NF83 (round 7, q11020 binder): the stand-in CCountedPointer_CCreatureActionBase / SCountBlock (and its CountedDestroy declaration of
//   0x00668610) replaced by the shared engine/CCountedPointer.h CCountedPointer<CCreatureActionBase>: SetAsPerformAction calls the
//   out-of-line Reset(T*) 0x00668D90 (was a stand-in operator=(T*) at that address), the inline ctor release is the header ReleaseData.
// Name fix (B2 kit B_LOOKAT_1, 2026-12-20): the local CBrainOutput::SetAsLookAtThing takes `const CThing&`, the PDB spelling
//   ?SetAsLookAtThing@CBrainOutput@@QAEXABVCThing@@J@Z (FableWin.pdb + Ego_r.pdb) its home 0x0093E760 now defines; was the pointer stand-in.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY   // only declared: DeleteData<CCreatureActionBase> is 0x00668610
#include "fable_compiler.h"
#include "engine/C3DVector.h"
class CThing { public:
    unsigned char _pad0[0x91];
    unsigned char m_flags91;                    // +0x91 bit 0: dead
};
class CBaseObject;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
// BEH5 respell (land1011bb, 2026-12-06; coordinator ruling BRIEF_BEH5 1, rename only): the stand-in struct CIntelligentPointerConstThing
// renamed to the PDB class CIntelligentPointer<const CThing> (an explicit specialization of the header template, same members, vtable
// 0x01237F1C ??_7?$CIntelligentPointer@$$CBVCThing@@@@6B@), so the parameter mangles V?$CIntelligentPointer@$$CBVCThing@@@@ as in Ego_r.pdb +
// FableWin.pdb. Name and access only (C03-2): the stand-in's v00 virtual is kept, so this object's copy of the vftable COMDAT has two
// slots where retail 0x01237F1C has one (0x0048A4F0); debt for a later port onto engine/CIntelligentPointer.h. Leaf bytes unchanged.
template<> class CIntelligentPointer<const CThing> : public CBaseIntelligentPointer { public:
    CIntelligentPointer() : CBaseIntelligentPointer() { }
    CIntelligentPointer(const CThing* item) : CBaseIntelligentPointer() { SetPItem((CBaseObject*)((CThing*)item)); }
    CIntelligentPointer& operator=(const CIntelligentPointer& other) { SetPItem((CBaseObject*)(((CThing*)other.GetPItem()))); return *this; }
};
inline bool IS_THING_ALIVE(const CBaseIntelligentPointer& p)
{
    if (((CThing*)p.GetPItem()) != 0) {
        if (!(((CThing*)p.GetPItem())->m_flags91 & 1))
            return true;
    }
    return false;
}
class CCreatureActionBase { public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10();
    virtual CCreatureActionBase* Clone() const; // slot 11 (+0x2c)
    long GetActionID() const;                   // 0x00692620
};
class CThingCreatureBase : public CThing { public:
    unsigned char _pad92[0x100 - 0x92];
    CCreatureActionBase* CurrentAction;         // +0x100
    bool IsPerformingAnyAction() const;               // 0x006622A0
};
#include "engine/CCountedPointer.h"   // CCountedPointer<CCreatureActionBase>: Reset(T*) 0x00668D90 out of line
class CNavigationInput { public:
    float Destination[3];
    float Proximity;
    long  MovementType;
    float Speed;
    CNavigationInput() : Proximity(0.0f), MovementType(0), Speed(0.0f) { }
};
class CBrainOutput { public:
    unsigned long                       Types;            // +0x00
    long                                LookFlags;        // +0x04
    CNavigationInput                    NavigationInput;  // +0x08
    CCountedPointer<CCreatureActionBase> PAction;         // +0x20
    C3DVector                           MoveToPos;        // +0x28
    C3DVector                           LookAtPos;        // +0x34
    CIntelligentPointer<const CThing>   LookAtThing;      // +0x40
    FABLE_FORCEINLINE void SetAsLookAtThing(const CThing& thing, long lookFlags)
    {
        Types |= 4;
        LookAtThing = CIntelligentPointer<const CThing>(&thing);
        LookFlags = lookFlags;
    }
    FABLE_FORCEINLINE void SetAsPerformAction(const CCreatureActionBase* action)
    {
        Types |= 8;
        PAction.Reset(action->Clone());
    }
    CBrainOutput() : NavigationInput(), PAction(), LookAtThing()
    {
        Types = 0;
        LookFlags = 0;
        PAction.ReleaseData();
    }
};
class CAIBrain { public:
    virtual void v00(); virtual void v01();
    virtual bool SuspendSuspendableProcess();                       // slot 2 (+0x08) 0x00A44840 ?SuspendSuspendableProcess@CSuspendableProcessMicrothread@@UAE_NXZ (Ego_r.pdb + FableWin.pdb, inherited; was the stand-in Yield; name-fix 2026-11-12)
    void SetOutput(const CBrainOutput& output);   // 0x0088B8F0 ?SetOutput@CAIBrain@@QAEXABVCBrainOutput@@@Z (Ego_r.pdb + FableWin.pdb; was the stand-in SetOutput; name-fix 2026-11-12)
    unsigned char _pad04[0x18 - 4];
    CThingCreatureBase* Creature;               // +0x18
};
enum EAIActionReturn { AI_ACTION_STOPPING = 1, AI_ACTION_DONE = 2, AI_ACTION_RUNNING = 4 };
class CAIStateGroupBase { public:
    virtual void v00();
    CAIBrain* PBrain;                           // +0x04
    unsigned char _pad08[0x0c];
protected:
    bool IsStopping() const;                          // 0x008FD010 (Ego_r.pdb protected const)
    EAIActionReturn AIAction_PerformActionTargetFaceAndWait(const CCreatureActionBase& action,   // protected (Ego_r.pdb IAE)
                                                            CIntelligentPointer<const CThing> target, bool stopWhenReplaced);
};


EAIActionReturn CAIStateGroupBase::AIAction_PerformActionTargetFaceAndWait(const CCreatureActionBase& action,
                                                                         CIntelligentPointer<const CThing> target,
                                                                         bool stopWhenReplaced)
{
    if (IsStopping())
        return AI_ACTION_STOPPING;
    long id = action.GetActionID();
    CBrainOutput output;
    output.SetAsPerformAction(&action);
    PBrain->SetOutput(output);
    PBrain->SuspendSuspendableProcess();
    while (PBrain->Creature->IsPerformingAnyAction() && !IsStopping() && IS_THING_ALIVE(target)
           && (!stopWhenReplaced || id == PBrain->Creature->CurrentAction->GetActionID())) {
        CBrainOutput look;
        look.SetAsLookAtThing(*((CThing*)target.GetPItem()), 0x11);
        PBrain->SetOutput(look);
        PBrain->SuspendSuspendableProcess();
    }
    if (IsStopping())
        return AI_ACTION_STOPPING;
    return AI_ACTION_DONE;
}