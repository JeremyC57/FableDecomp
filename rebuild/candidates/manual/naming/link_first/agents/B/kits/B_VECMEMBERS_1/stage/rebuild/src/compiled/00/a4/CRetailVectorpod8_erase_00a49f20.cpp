// std::vector<CComplexNumber>::erase(iterator first, iterator last) -- move the tail down with the counted copy, set the finish, return first
// Leaf: ?erase@?$vector@VCComplexNumber@@V?$allocator@VCComplexNumber@@@std@@@std@@QAEPAVCComplexNumber@@PAV3@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A49F20, 59 bytes, thiscall `ret 8`.
// Identity: called by CSpeechFrame::ReadFromFile 0x00A49240 (on a CArray<CComplexNumber>, whose base is this vector), which fixes the element.
// Form: the STLport 4.6 text of stlport/fable_containers.h, explicitly instantiated, as the landed 0x00515C20.
#define FABLE_RETAIL_STLP_VECTOR
class CComplexNumber { public: float Real; float Imaginary; };   // 8 bytes, as 0x00A49240
#include "stlport/fable_containers.h"

template CComplexNumber* std::vector<CComplexNumber >::erase(CComplexNumber*, CComplexNumber*);
