// std::__uninitialized_fill_n<pair<unsigned long, C3DMeshVolume>*, unsigned int, pair<unsigned long, C3DMeshVolume> >(.., const __false_type&) -- STLport 4.6 _uninitialized.h: placement copy-construct n (id, mesh volume) pairs at first, return the end.
// Leaf: ??$__uninitialized_fill_n@PAU?$pair@KVC3DMeshVolume@@@std@@IU12@@std@@YIPAU?$pair@KVC3DMeshVolume@@@0@PAU10@IABU10@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A32FB0, __fastcall (first ecx, n edx), ret 8. RELOCATION_MATCH; __fastcall through the header's existing FABLE_RETAIL_GROUP_REMAP_PASS29 opt-in (no per-row flag).
// Identity: spelt as its callers vector<pair<unsigned long, C3DMeshVolume> >::_M_insert_overflow 0x00A34F00 and ::_M_fill_insert 0x00A35010 bind it (reloc_bindings); 8 / 8 shared COMDATs comdat_cmp IDENTICAL to each. Element engine/C3DMeshVolume.h.
#define FABLE_RETAIL_GROUP_REMAP_PASS29
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C3DMeshVolume.h"
template std::pair<unsigned long, C3DMeshVolume> * FABLE_FASTCALL std::__uninitialized_fill_n<std::pair<unsigned long, C3DMeshVolume> *, unsigned int, std::pair<unsigned long, C3DMeshVolume> >(std::pair<unsigned long, C3DMeshVolume> *, unsigned int, std::pair<unsigned long, C3DMeshVolume> const &, std::__false_type const &);
