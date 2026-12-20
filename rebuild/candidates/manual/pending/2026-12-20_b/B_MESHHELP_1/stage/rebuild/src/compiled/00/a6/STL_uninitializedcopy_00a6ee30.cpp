// std::__uninitialized_copy<pair<CCharString, C3DDummyObject>*, pair<CCharString, C3DDummyObject>*>(.., const __false_type&) -- STLport 4.6 _uninitialized.h: placement copy-construct [first, last) of (name, dummy object) pairs into raw storage at result, return the end.
// Leaf: ??$__uninitialized_copy@PAU?$pair@VCCharString@@VC3DDummyObject@@@std@@PAU12@@std@@YIPAU?$pair@VCCharString@@VC3DDummyObject@@@0@PAU10@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A6EE30, __fastcall (first ecx, last edx), ret 8. RELOCATION_MATCH; __fastcall through the header's existing FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26 opt-in (no per-row flag).
// Identity: spelt as its caller vector<pair<CCharString, C3DDummyObject> >::_M_insert_overflow 0x00A720E0 binds it (reloc_bindings); 4 / 4 shared COMDATs comdat_cmp IDENTICAL to 0x00A720E0. Elements fable_string.h + engine/C3DDummyObject.h.
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_CCHARSTRING
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/C3DDummyObject.h"
template std::pair<CCharString, C3DDummyObject> * FABLE_FASTCALL std::__uninitialized_copy<std::pair<CCharString, C3DDummyObject> *, std::pair<CCharString, C3DDummyObject> *>(std::pair<CCharString, C3DDummyObject> *, std::pair<CCharString, C3DDummyObject> *, std::pair<CCharString, C3DDummyObject> *, std::__false_type const &);
