// std::__uninitialized_copy(CActionInputControl const* first, CActionInputControl const* last, CActionInputControl* result, std::__false_type const&) -- STLport 4.6 _uninitialized.h: copy-construct [first, last) into raw storage at result (placement new per element), return the end
// Leaf: ??$__uninitialized_copy@PBVCActionInputControl@@PAV1@@std@@YIPAVCActionInputControl@@PBV1@0PAV1@ABU__false_type@0@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0040FC50, 74 bytes, /Gr `__fastcall` TU (first argument ecx, second edx, the rest on the stack), `ret 8`.
// Identity: the only caller is vector<CActionInputControl>::operator= 0x00411B90 (Ego_r.pdb and FableWin.pdb), 28-byte elements.
// Body: the STLport 4.6 template from the shared model rebuild/include/stlport/fable_containers.h, explicitly instantiated over CActionInputControl.
#include "stlport/fable_containers.h"
#include "engine/CActionInputControl.h"
template CActionInputControl* std::__uninitialized_copy<const CActionInputControl*, CActionInputControl*>(const CActionInputControl*, const CActionInputControl*, CActionInputControl*, const std::__false_type&);
