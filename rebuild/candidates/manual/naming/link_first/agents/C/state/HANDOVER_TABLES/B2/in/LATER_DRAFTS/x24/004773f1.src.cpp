// Leaf: ??0CEngineLocalDetailLayerDef@@QAE@ABV0@@Z
// CEngineLocalDetailLayerDef::CEngineLocalDetailLayerDef(const CEngineLocalDetailLayerDef& other) -- copy constructor: the CParentDefClassBase base, this class's vtable, then the two vectors at +0x3c and +0x48 copy-constructed out of line
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004773F1, length 51 bytes.
// Callees: CParentDefClassBase::CParentDefClassBase(const&) @ 0x0046EE98, vector<float>'s copy constructor @ 0x00477428 and
// vector<CEngineLocalDetailObjectDef>'s @ 0x004774D6. Vtable 0x012362E4 =
// CEngineLocalDetailLayerDef (rtti-vtables.tsv). Shape: the other object stays in edi; the first member address is formed with `lea`, the second with
// `add edi,48h` after the first call (edi is dead afterwards).
// Layout: CParentDefClassBase is the retail def chain from the shared headers (FABLE_RETAIL_DEF_CLASS_BASE opt-in:
//   vtable 0x01230CBC, 0x39 bytes packed; ctor 0x00430370, ~CParentDefClassBase 0x00430300, copy 0x0046EE98,
//   operator= 0x00431ED0).
// Class: engine/CEngineLocalDetailLayerDef.h (Ego_r.pdb). It declares no copy constructor: this is the implicit one, its two vectors copied out of line.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/CEngineLocalDetailObjectDef.h"
#include "engine/CEngineLocalDetailLayerDef.h"
#pragma optimize("s", on)
// scaffolding, not retail: this instantiation only makes the compiler write the implicit copy constructor
template void std::_Construct<CEngineLocalDetailLayerDef, CEngineLocalDetailLayerDef>(CEngineLocalDetailLayerDef*, const CEngineLocalDetailLayerDef&);
