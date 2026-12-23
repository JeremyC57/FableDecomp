// CTCAISummon::~CTCAISummon() -- destroy the component's members (_List_base<CIntelligentPointer<CThing> >::~_List_base 0x004B8940 (MySummonedCreatures +0x10), the PSummonDef (+0x0C) release inline), then the CTCBase part
// Leaf: ??1CTCAISummon@@UAE@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E1856, 40 bytes, thiscall, tail-jumps to ~CTCBase 0x00686830.
// Identity (proven): its only caller is the class's scalar deleting destructor 0x004E183A (landed, with the stand-in callee name
//   ?CTCAISummon_Destruct@@YIXPAX@Z); RTTI .?AVCTCAISummon@@ : CTCBase; the destroyed members are Ego_r.pdb CTCAISummon's at their retail offsets.
// Callees: _List_base<CIntelligentPointer<CThing> >::~_List_base 0x004B8940 (MySummonedCreatures +0x10), the PSummonDef (+0x0C) release inline; ~CTCBase 0x00686830 (tail jump).
// Shape (family K119, representative 0x004DC03D): an out-of-line destructor with no vptr store (the compiler-generated one,
//   kept out of line by the ??_G that calls it): members in reverse order, the CDefPointer's inline `if (Object) {
//   Object->Release(); Object = 0; }` (Release: `if (--RefCount == 0) Destroy();`), then the base destructor; size TU (`and [m],0`).
// B_LISTSWAP_1 (2026-12-22): the row-local std::list gives way to stlport/fable_containers.h; this size-mode TU expands ~list and calls ~_List_base.
#define FABLE_RETAIL_CTCBASE
#include "fable_compiler.h"
#include "engine/CTCBase.h"
class CCharString; enum ETCInterfaceType;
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
class CSummonDef;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE            // clear 0x004B8050 stays a call in the copies
#define FABLE_RETAIL_STLP_LIST_CTHING_POINTER_DTORS_SPEED_BODY   // speed-mode copies of ~list and ~_List_base, as in their homes (0x004B96F0, 0x004B8940)
#include "stlport/fable_containers.h"
#pragma optimize("s", on)   // the opt-in above ends in the command-line mode; this row and its end-of-TU copies are size-mode
class CThing;
class CTCAISummon : public CTCBase {
public:
    CTCAISummon(CThing & a0) : CTCBase(a0) { }          // scaffolding for the table
private:
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnInitialActivate();
    virtual void FrameUpdate();
    virtual bool HasFrameUpdate() const;
                             // the destructor is the implicit one
public:
    CDefPointer<const CSummonDef> PSummonDef;            // +0x0C
    std::list<CIntelligentPointer<CThing> > MySummonedCreatures;   // +0x10
    long LastSummonTick;                                 // +0x14
};
CTCAISummon* Make_004e1856(CThing & a0) { return new CTCAISummon(a0); }                // emits the vtable, so the ??_G and the out-of-line implicit ??1