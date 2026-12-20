// std::vector<CEngineLandscapeRenderer::CSubPatchSorterEntry>::_M_insert_overflow(pointer position, const value_type& x, const __false_type&, size_type fill_len, bool atend) -- STLport growth insert for the landscape renderer's 8-byte sub-patch sort entries
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B6C4C0, 259 bytes (+ int3 padding), thiscall, `ret 14h` (five arguments).
// Leaf: ?_M_insert_overflow@?$vector@UCSubPatchSorterEntry@CEngineLandscapeRenderer@@V?$allocator@UCSubPatchSorterEntry@CEngineLandscapeRenderer@@@std@@@std@@IAEXPAUCSubPatchSorterEntry@CEngineLandscapeRenderer@@ABU34@ABU__false_type@2@I_N@Z
// Identity: STLport 4.6 _vector.c _M_insert_overflow (no EH), every callee inline. Callers CEngineLandscapeRenderer 0x00B67E30 and
//   0x00B6C840 (both on engine/CEngineLandscapeRenderer.h, FABLE_RETAIL_CENGINELANDSCAPERENDERER_ZSORT) bind
//   ?_M_insert_overflow@?$vector@UCSubPatchSorterEntry@CEngineLandscapeRenderer@@...@std@@QAEXPAUCSubPatchSorterEntry@...I_N@Z and
//   emit it pick-any; the element is the header's CSubPatchSorterEntry (8 bytes), replacing the placeholder CUnprovenElement_00b6c4c0.
// Port (B_STDAUX_1): the row-local vector / element models are gone; one explicit instantiation under the callers' opt-ins (pick-any,
//   comdat_cmp IDENTICAL to both callers' copies).
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_ZSORT
#include "engine/CEngineLandscapeRenderer.h"

template void std::vector<CEngineLandscapeRenderer::CSubPatchSorterEntry, std::allocator<CEngineLandscapeRenderer::CSubPatchSorterEntry> >::_M_insert_overflow(
    CEngineLandscapeRenderer::CSubPatchSorterEntry*, const CEngineLandscapeRenderer::CSubPatchSorterEntry&, const std::__false_type&, unsigned int, bool);
