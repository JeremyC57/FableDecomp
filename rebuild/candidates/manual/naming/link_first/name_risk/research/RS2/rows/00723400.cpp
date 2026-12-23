// CTCPhysicsLight::CTCPhysicsLight(CThing* thing) -- CTCPhysicsBase base, AffectedByGravity cleared
// Retail: Fable.exe (TLC, VC7.1) @ 0x00723400, 29 bytes. Stores vtable 0x01265DFC = CTCPhysicsLight (rtti-vtables.tsv).
// Callees: CTCPhysicsBase::CTCPhysicsBase @ 0x006B0730.
// Layout (PDB CTCPhysicsLight, 0x44; no engine header): CTCPhysicsBase 0x40 (engine/CTCPhysicsBase.h is a flat non-polymorphic
//   struct, so the polymorphic base is modelled locally for the constructor), AffectedByGravity bool:1 at +0x40.
// Shape: the bit cleared (`and byte ptr [esi+40h],0FEh`) before the vtable store.
// Leaf: ??0CTCPhysicsLight@@QAE@AAVCThing@@@Z
// Respelled 2026-11-16: CTCPhysicsBase(CThing&) (0x006B0730, as Ego_r.pdb and FableWin.pdb spell it); this constructor too (Ego_r.pdb and FableWin.pdb).
#define FABLE_RETAIL_MULTISHOT_LIFETIMES_PASS23
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#include "engine/CTCPhysicsBase.h"
class C3DVector; class CCharString; class CPhysicsDebugInfo;
class CThing;


struct CTCPhysicsLight : CTCPhysicsBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
    virtual void SetPosition(const C3DVector &);
    virtual void ResetPosition(const C3DVector &);
    virtual void OnCreate();
    virtual void Move();
    virtual bool IsAffectedByGravity() const;
    virtual void FillPhysicsDebugInfoForSelf(CPhysicsDebugInfo &) const;

    bool AffectedByGravity : 1;             // +0x40 bit 0
    CTCPhysicsLight(CThing& thing);
};

CTCPhysicsLight::CTCPhysicsLight(CThing& thing)
    : CTCPhysicsBase(thing)
{
    AffectedByGravity = false;
}