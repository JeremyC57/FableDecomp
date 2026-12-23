// std::back_insert_iterator<std::vector<CThing*> >::operator=(CThing* const& value) -- STLport back inserter assignment: push the thing pointer onto the target vector, returning the inserter
// Leaf: ??4?$back_insert_iterator@V?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@std@@QAEAAV01@ABQAVCThing@@@Z
// Retail: Fable.exe @ 0x0080EB40, 61 bytes, `ret 4`: __fastcall (this = the inserter -> esi), the value reference on the
//   stack; returns this.
// No callers (an unreferenced COMDAT of the CTCDExplosion TU's transform into back_inserter(vector<CThing*>)).
// Callee: vector<CThing*>::_M_insert_overflow(pointer, const T&, const __true_type&, size_type, bool) 0x00436AC0
//   (the shared body, kept out of line as in its own row).
// Label: catalogued `Vector_PushBack_U32` (descriptive).
// Shape: STLport `container->push_back(value); return *this;` with push_back inlined (placement-new null test,
//   `add [ecx+4],4`; else the overflow with the empty __true_type temporary homed on the value parameter's slot, which
//   needs the overflow body visible and out of line, which never touches its tag -- GOTCHA 1276).
#define FABLE_RETAIL_STLP_BACK_INSERTER
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "stlport/fable_containers.h"

class CThing;
template std::back_insert_iterator<std::vector<CThing*> >& std::back_insert_iterator<std::vector<CThing*> >::operator=(CThing* const&);
