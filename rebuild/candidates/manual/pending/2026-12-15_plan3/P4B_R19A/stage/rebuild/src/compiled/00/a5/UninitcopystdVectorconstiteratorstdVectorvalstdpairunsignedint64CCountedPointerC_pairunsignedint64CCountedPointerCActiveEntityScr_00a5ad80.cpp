// std::__uninitialized_copy(const std::pair<long, CCountedPointer<CContainmentVolume> >* first, const std::pair<long, CCountedPointer<CContainmentVolume> >* last, std::pair<long, CCountedPointer<CContainmentVolume> >* result, std::__false_type const&) -- STLport 4.6 _uninitialized.h:
// copy-construct [first, last) into raw storage at result (placement new per element: the pair copy constructor), return the end
// Leaf: ??$__uninitialized_copy@PBU?$pair@JV?$CCountedPointer@VCContainmentVolume@@@@@std@@PAU12@@std@@YIPAU?$pair@JV?$CCountedPointer@VCContainmentVolume@@@@@0@PBU10@0PAU10@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A5AD80, `__fastcall` (first ecx, last edx, result and the tag reference on the stack), `ret 8`.
// Identity: T from the caller: 00a5ae00 (its own std spelling names vector<std::pair<long, CCountedPointer<CContainmentVolume> > >) calls this copy through the binder spelled as above.
// Body: the STLport 4.6 template of the shared model rebuild/include/stlport/fable_containers.h, explicitly instantiated over std::pair<long, CCountedPointer<CContainmentVolume> >
//   (K / V from engine/CCountedPointer.h; FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26: the non-POD copy on its native fastcall ABI,
//   as landed row 0x004477C0).
// Was the generated stand-in ?Uninit_copy@@YIPAUElem@@PAU1@00UTag@@@Z; its notes (pre-port, local models):
//   _Uninit_copy 12B-stride element (3 dwords; 3rd is refcounted). base /O2 /Oy. family len56 x7 (00448280).
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#include "rebuild_abi.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"

class CContainmentVolume;
typedef std::pair<long, CCountedPointer<CContainmentVolume> > Elem;
template Elem* __fastcall std::__uninitialized_copy<const Elem*, Elem*>(const Elem*, const Elem*, Elem*, const std::__false_type&);
