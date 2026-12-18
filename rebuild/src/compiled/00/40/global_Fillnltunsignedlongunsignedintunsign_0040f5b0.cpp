// std::uninitialized_fill_n<CWideString*, unsigned int, CWideString>(first, n, x) -- copy-construct n wide strings from x into raw
//   storage, returns the end
// Leaf: ??$uninitialized_fill_n@PAVCWideString@@IV1@@std@@YIPAVCWideString@@PAV1@IABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0040F5B0, __fastcall (first ecx, n edx, x on the stack): per element the placement-new null test
//   and the CWideString copy constructor 0x0099B720.
// Identity: STLport 4.6 _uninitialized.h `uninitialized_fill_n` -> non-POD `__uninitialized_fill_n` -> `_Construct`
//   (stlport/fable_containers.h). reloc_bindings binds this spelling -> 0x0040F5B0 from the landed caller 0x004126E0
//   vector<CWideString>::_M_fill_insert. The landed `Fill_n(unsigned long*, unsigned int, unsigned long)` over a ULSlot stand-in was a
//   placeholder (catalog "_Fill_n<unsigned long*, ...>", a Dinkumware label).
// Shape: the header's __fastcall out-of-line opt-in (FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE); explicit instantiation emits it.
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#include "fable_string.h"
#include "stlport/fable_containers.h"

template CWideString* __fastcall std::uninitialized_fill_n(CWideString* first, unsigned int n, const CWideString& x);
