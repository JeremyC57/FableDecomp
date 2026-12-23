// std::__copy(CActionInputControl const* first, CActionInputControl const* last, CActionInputControl* result, std::random_access_iterator_tag const&, int*) -- STLport 4.6 _algobase.h: random-access counted forward copy `for (n = last - first; n > 0; --n) *result++ = *first++`, return the advanced result
// Leaf: ??$__copy@PBVCActionInputControl@@PAV1@H@std@@YIPAVCActionInputControl@@PBV1@0PAV1@ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0040E9D0, 72 bytes, `__fastcall` (first argument ecx, second edx, the rest on the stack), `ret 0xc`.
// Identity: the only caller is vector<CActionInputControl>::operator= 0x00411B90 (Ego_r.pdb and FableWin.pdb), 28-byte elements.
// Body: the STLport 4.6 template from the shared model rebuild/include/stlport/fable_containers.h, explicitly instantiated over CActionInputControl.
#include "stlport/fable_containers.h"
#include "engine/CActionInputControl.h"
template CActionInputControl* std::__copy<const CActionInputControl*, CActionInputControl*, int>(const CActionInputControl*, const CActionInputControl*, CActionInputControl*, const std::random_access_iterator_tag&, int*);
