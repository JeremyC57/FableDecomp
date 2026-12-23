// CTCVillageMember::~CTCVillageMember() -- destroy the component's members (~CBaseIntelligentPointer 0x00A01C10 (PVillage +0x10), the PDef (+0x0C) release inline), then the CTCBase part
// Leaf: ??1CTCVillageMember@@UAE@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DC659, 40 bytes, thiscall, tail-jumps to ~CTCBase 0x00686830.
// Identity (proven): its only caller is the class's scalar deleting destructor 0x004DC63D (landed, with the stand-in callee name
//   ?CTCVillageMember_Destruct@@YIXPAX@Z); RTTI .?AVCTCVillageMember@@ : CTCBase; the destroyed members are Ego_r.pdb CTCVillageMember's at their retail offsets.
// Callees: ~CBaseIntelligentPointer 0x00A01C10 (PVillage +0x10), the PDef (+0x0C) release inline; ~CTCBase 0x00686830 (tail jump).
// Shape (family K119, representative 0x004DC03D): an out-of-line destructor with no vptr store (the compiler-generated one,
//   kept out of line by the ??_G that calls it): members in reverse order, the CDefPointer's inline `if (Object) {
//   Object->Release(); Object = 0; }` (Release: `if (--RefCount == 0) Destroy();`), then the base destructor; size TU (`and [m],0`).
#define FABLE_RETAIL_CTCBASE
#include "fable_compiler.h"
#include "engine/CTCBase.h"
class CCharString; class CPersistContext; enum ETCInterfaceType;
#pragma optimize("s", on)
class CDefPointeeBase {                                  // counted def object: vptr, reference count at +4
public:
    virtual void v00();
    virtual void Destroy();                              // slot 1
    long RefCount;                                       // +0x04
    FABLE_FORCEINLINE void Release()
    {
        if (--RefCount == 0)
            Destroy();
    }
};
template <class T> class CDefPointer {                   // Ego_r.pdb: CDefPointeeBase* Object
public:
    CDefPointeeBase* Object;                             // +0x00
    FABLE_FORCEINLINE ~CDefPointer()
    {
        if (Object) {
            Object->Release();
            Object = 0;
        }
    }
};
class CVillageMemberDef;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CThing;
class CTCVillageMember : public CTCBase {
public:
    CTCVillageMember(CThing & a0) : CTCBase(a0) { }          // scaffolding for the table
private:
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnCreate();
    virtual void OnKill();
    virtual void OnInitialActivate();
    virtual void OnSerialise(CPersistContext &, bool);
    virtual bool IsComponentSerialisable() const;
                             // the destructor is the implicit one
public:
    CDefPointer<const CVillageMemberDef> PDef;           // +0x0C
    CIntelligentPointer<CThing> PVillage;                // +0x10
    unsigned __int64 VillageUID;                         // +0x18
};
CTCVillageMember* Make_004dc659(CThing & a0) { return new CTCVillageMember(a0); }                // emits the vtable, so the ??_G and the out-of-line implicit ??1