// CAIFilter_ShouldStillBeWorkingInWarehouse::~CAIFilter_ShouldStillBeWorkingInWarehouse() -- destroy the creature and task intelligent pointers, then the filter base (its vtable restored)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009439D0, length 27 bytes.
// Leaf: ??1CAIFilter_ShouldStillBeWorkingInWarehouse@@QAE@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Label correction: the catalog "_Dest_val<..., std::pair<long, CMusicManager::CRegisteredMusicEntry>>" is propagated.
// The body destroys two 8-byte intelligent pointers at +0x10 and +0x08 (~CBaseIntelligentPointer @ 0x00A01C10) and then
// stores vtable 0x0128FD20 = CAIStateGroupBase::CAIFilterBase (rtti-vtables). Ego_r.pdb CAIFilter_ShouldStillBeWorking-
// InWarehouse (24 bytes) is exactly that: vptr, PTCVillage +4, PTask (CIntelligentPointer<CVillageTaskCarryCrate>) +8,
// PCreature (CIntelligentPointer<CThingAICreature>) +0x10; its own vtable is 0x01292A8C. No call or address reference
// to this body was found (the inlined copies serve the callers).
// Callees: CBaseIntelligentPointer::~CBaseIntelligentPointer @ 0x00A01C10 (twice).
// Shape: no derived vtable store -- the filter's destructor stores nothing of its own (`__declspec(novtable)` on the
// derived class, GOTCHAS 24o), the members die in reverse order, then the base's inline destructor stores the
// CAIFilterBase vtable. CIntelligentPointer<T>'s compiler-generated destructor drops its vtable reset.
class CThing;
class CTCVillage;
class CVillageTaskCarryCrate;
class CThingAICreature;
class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CAIStateGroupBase { public:
    class CAIFilterBase { public:                  // vtable 0x0128FD20
        virtual bool operator()(CThing* thing) const;   // 0x00916A50
        ~CAIFilterBase() { }
    };
};
class __declspec(novtable) CAIFilter_ShouldStillBeWorkingInWarehouse : public CAIStateGroupBase::CAIFilterBase {   // vtable 0x01292A8C
public:
    CTCVillage*                                  PTCVillage;   // +0x04
    CIntelligentPointer<CVillageTaskCarryCrate>  PTask;        // +0x08
    CIntelligentPointer<CThingAICreature>        PCreature;    // +0x10
    virtual bool operator()(CThing* thing) const;              // 0x009444E0
    ~CAIFilter_ShouldStillBeWorkingInWarehouse();
};

inline CAIFilter_ShouldStillBeWorkingInWarehouse::~CAIFilter_ShouldStillBeWorkingInWarehouse()
{
}

namespace {
// Inline-budget: scaffolding, not retail: makes this object emit the function above as the pick-any copy its callers have. Internal to this TU; never called.
#pragma inline_depth(0)
void ReferenceDestructor(CAIFilter_ShouldStillBeWorkingInWarehouse& object) { object.CAIFilter_ShouldStillBeWorkingInWarehouse::~CAIFilter_ShouldStillBeWorkingInWarehouse(); }
#pragma inline_depth()
}
