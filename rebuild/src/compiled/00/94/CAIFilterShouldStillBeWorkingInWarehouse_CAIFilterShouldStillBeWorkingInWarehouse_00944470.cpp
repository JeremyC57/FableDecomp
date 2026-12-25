// CAIFilter_ShouldStillBeWorkingInWarehouse::CAIFilter_ShouldStillBeWorkingInWarehouse(CIntelligentPointer<CVillageTaskCarryCrate> task, CIntelligentPointer<CThingAICreature> creature, const CTCVillage* village) -- builds the warehouse-work filter from two by-value intelligent pointers and the village
// Leaf: ??0CAIFilter_ShouldStillBeWorkingInWarehouse@@QAE@V?$CIntelligentPointer@VCVillageTaskCarryCrate@@@@V?$CIntelligentPointer@VCThingAICreature@@@@PBVCTCVillage@@@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00944470, length 108 bytes (+ int3 padding), `ret 14h`.
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, ::GetPItem @ 0x00A01B50,
// ::SetPItem @ 0x00A01B90, ::~CBaseIntelligentPointer @ 0x00A01C10 (the by-value arguments, callee-destroyed).
// Shape: vtable 0x01292A8C (rtti-vtables.tsv: CAIFilter_ShouldStillBeWorkingInWarehouse) then the village
// pointer at +4 (init list; loaded before the pushes), then two CIntelligentPointer members (+8 vtable
// 0x0128B0B0, +0x10 vtable 0x0123E7E0) each copy-constructed with the inline family-44 copy constructor
// (base ctor, own vtable, SetPItem(other.GetPItem())). The two 8-byte by-value pointer arguments are
// destroyed at the end through the base destructor (the derived classes declare none). The members'
// roles come from operator() at 0x009444E0 (+8 has a byte flag at +0x18 and a slot-7 test against +0x10).
#define FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32
class CBaseObject;
class CTCVillage;

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#include "engine/CIntelligentPointer.h"

class CThing;
class CThingAICreature;
class CVillageTaskCarryCrate;


struct CAIFilter_ShouldStillBeWorkingInWarehouse {
    const CTCVillage*        PTCVillage;                // +0x04
    CIntelligentPointer<CVillageTaskCarryCrate> PTask;                  // +0x08
    CIntelligentPointer<CThingAICreature> PCreature;              // +0x10
    virtual bool operator()() const;                // 0x009444E0, vftable slot 0 (Ego_r + FableWin ??RCAIFilter_ShouldStillBeWorkingInWarehouse@@UBE_NXZ)
    CAIFilter_ShouldStillBeWorkingInWarehouse(CIntelligentPointer<CVillageTaskCarryCrate> task, CIntelligentPointer<CThingAICreature> creature, const CTCVillage* village);
};

CAIFilter_ShouldStillBeWorkingInWarehouse::CAIFilter_ShouldStillBeWorkingInWarehouse(CIntelligentPointer<CVillageTaskCarryCrate> task, CIntelligentPointer<CThingAICreature> creature, const CTCVillage* village)
    : PTCVillage(village)
    , PTask(task)
    , PCreature(creature)
{
}
#pragma optimize("s", on)   // the deleting destructors that the compiler writes at the end of the file are size-mode code in Fable.exe
