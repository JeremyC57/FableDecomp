// CTCPhysicsLight::CTCPhysicsLight(CThing* thing) -- CTCPhysicsBase base, AffectedByGravity cleared
// Retail: Fable.exe (TLC, VC7.1) @ 0x00723400, 29 bytes. Stores vtable 0x01265DFC = CTCPhysicsLight (rtti-vtables.tsv).
// Callees: CTCPhysicsBase::CTCPhysicsBase @ 0x006B0730.
// Layout (PDB CTCPhysicsLight, 0x44; no engine header): CTCPhysicsBase 0x40 (engine/CTCPhysicsBase.h), AffectedByGravity bool:1 at +0x40.
// Shape: the bit cleared (`and byte ptr [esi+40h],0FEh`) before the vtable store.
// Leaf: ??0CTCPhysicsLight@@QAE@AAVCThing@@@Z
// Respelled 2026-11-16: CTCPhysicsBase(CThing&) (0x006B0730, as Ego_r.pdb and FableWin.pdb spell it); this constructor too (Ego_r.pdb and FableWin.pdb).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_ORIGINAL_CTOR_PASS23   // CTCPhysicsBase(CThing&) 0x006B0730
#include "engine/ETCInterfaceType.h"
#include "engine/CTCPhysicsBase.h"
class CPhysicsDebugInfo;

// The virtual functions as both PDBs have them; the destructor is the compiler's (both PDBs), so its deleting destructor calls ~CTCPhysicsBase 0x006B14F0.
class CTCPhysicsLight : public CTCPhysicsBase {
public:
    CTCPhysicsLight(CThing& thing);
    virtual void SetPosition(const C3DVector&);                         // 0x007233B0
    virtual void ResetPosition(const C3DVector&);                       // 0x00723320
    virtual bool IsAffectedByGravity() const;                           // 0x00723440
    virtual void OnCreate();                                            // 0x007232E0
    virtual void Move();                                                // 0x00723360
    virtual void FillPhysicsDebugInfoForSelf(CPhysicsDebugInfo&) const; // 0x00723350
    virtual CCharString GetClassTypeName() const;                       // 0x00723420
protected:
    bool AffectedByGravity : 1;             // +0x40 bit 0
};

CTCPhysicsLight::CTCPhysicsLight(CThing& thing)
    : CTCPhysicsBase(thing)
{
    AffectedByGravity = false;
}