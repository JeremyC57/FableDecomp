// std::__copy_backward_ptrs<C3DVertex2*, C3DVertex2*>(.., const __false_type&) -- STLport 4.6 _algobase.h: the non-trivial-assignment dispatch to the counted random-access __copy_backward (inlined), assigning the 32-byte mesh vertices backwards onto the range ending at result.
// Leaf: ??$__copy_backward_ptrs@PAVC3DVertex2@@PAV1@@std@@YIPAVC3DVertex2@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A95A70, __fastcall (first ecx, last edx), ret 8. MATCH; out of line and __fastcall through the header's existing FABLE_RETAIL_THEME_FILL_HELPERS_PASS30 opt-in (no per-row flag).
// Identity: spelt as its caller vector<C3DVertex2>::_M_fill_insert 0x00A97040 binds it (reloc_bindings); element engine/C3DVertex2.h (Ego_r.pdb, 0x20 bytes). Self respell onto the shared headers (pick-any COMDAT).
#define FABLE_RETAIL_THEME_FILL_HELPERS_PASS30
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVertex2.h"
template C3DVertex2* FABLE_FASTCALL std::__copy_backward_ptrs<C3DVertex2*, C3DVertex2*>(C3DVertex2*, C3DVertex2*, C3DVertex2*, const std::__false_type&);
