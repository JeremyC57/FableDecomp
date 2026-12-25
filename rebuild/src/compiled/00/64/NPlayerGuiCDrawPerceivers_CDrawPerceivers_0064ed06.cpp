// NPlayerGui::CDrawPerceivers::CDrawPerceivers(CPlayerGui&, std::vector<CDrawBase*>&) -- CDrawBase(gui, list), two zero counters, a zero and a unit
//   float, a zero word, a list member built with a default allocator, own vtable, three primitive handles reserved.
// Leaf: ??0CDrawPerceivers@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0064ED06, length 73 bytes.
// Callees: NPlayerGui::CDrawBase::CDrawBase @ 0x0064CC65 (`push [ebp+0Ch] ; push [ebp+8]`), the list constructor @ 0x00655AD8 (on +0x3c, the empty
//   allocator tag by reference, homed in the high byte of a dead argument slot `lea eax,[ebp+0Fh]`), the primitive-handle vector's Reserve @ 0x00443F90
//   (on +0x1c, 3). Vtable 0x0125A670 is not in rtti-vtables.tsv (a CDrawBase-derived drawer with counters, two floats and a list); the chunk label
//   "CDrawMeleeActionButtonEffects::CDrawMeleeActionButtonEffects" belongs to the sibling @ 0x00654258 (vtable 0x0125A714). Frame-pointer size TU.
// Shape: the float zero/one go through `fldz`/`fld1`, the longs share `xor eax,eax`; the vtable store sits between the tag's lea and the list call.
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#pragma optimize("y", off)
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NPlayerGui_CDrawPerceivers.h"
#pragma optimize("s", on)
namespace NPlayerGui {
CDrawPerceivers::CDrawPerceivers(CPlayerGui& gui, std::vector<CDrawBase*>& drawList)
    : CDrawBase(gui, drawList),
      State((EPerceivedState)0), Allegiance((EPerceivedAllegiance)0), FrameInterp(0.0f), ThrobScale(1.0f), ThingCount(0)
{
    PrimitiveHandles.resize(3);
}
}
