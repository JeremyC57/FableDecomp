// CAIFilter_ShouldStillBeWorkingInWarehouse::~CAIFilter_ShouldStillBeWorkingInWarehouse() -- destroy the creature and task intelligent pointers, then the filter base (its vtable restored)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009439D0, length 27 bytes.
// Leaf: ??1CAIFilter_ShouldStillBeWorkingInWarehouse@@QAE@XZ
// Label correction: the catalog "_Dest_val<..., std::pair<long, CMusicManager::CRegisteredMusicEntry>>" is propagated.
// The body destroys two 8-byte intelligent pointers at +0x10 and +0x08 (~CBaseIntelligentPointer @ 0x00A01C10) and then
// stores vtable 0x0128FD20 = CAIStateGroupBase::CAIFilterBase (rtti-vtables). Ego_r.pdb CAIFilter_ShouldStillBeWorking-
// InWarehouse (24 bytes) is exactly that: vptr, PTCVillage +4, PTask (CIntelligentPointer<CVillageTaskCarryCrate>) +8,
// PCreature (CIntelligentPointer<CThingAICreature>) +0x10; its own vtable is 0x01292A8C. No call or address reference
// to this body was found (the inlined copies serve the callers).
// Callees: CBaseIntelligentPointer::~CBaseIntelligentPointer @ 0x00A01C10 (twice).
// Shape: no derived vtable store -- the shared class (engine/CAIFilter_ShouldStillBeWorkingInWarehouse.h) declares no
// destructor, and VC7.1's own one stores no vtable of the class; the members die in reverse order, then the base's
// inline destructor stores the CAIFilterBase vtable. The same holds for the destructors of CIntelligentPointer<T>.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_FILTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CAIFilter_ShouldStillBeWorkingInWarehouse.h"
namespace {
// Fidelity: scaffolding, not retail: a function that is never called; it makes the compiler write the destructor down.
void DeleteFilters(CAIFilter_ShouldStillBeWorkingInWarehouse* filters) { delete[] filters; }
}
