// std::vector::resize(unsigned int new_size) -- vector<CEngineLandscapeRenderer::CSubPatchSorterEntry>::resize(n): erase the surplus tail, or append value-initialised (zeroed) sorter entries up to the new size
// Leaf: ?resize@?$vector@UCSubPatchSorterEntry@CEngineLandscapeRenderer@@V?$allocator@UCSubPatchSorterEntry@CEngineLandscapeRenderer@@@std@@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B6CC90, 85 bytes, thiscall `ret 4`.
// Callers: none found (no direct call, jump or address reference; an out-of-line COMDAT the linker kept).
// Callees: vector::erase(first, last) 0x00B6C0D0 (thiscall, returns the iterator, dropped), vector::_M_fill_insert(pos, n, x)
//   0x00B6C840.
// Element: the callees fix it -- the same _M_fill_insert 0x00B6C840 is called at 0x00B68EDA on the renderer's +0x5E4
//   vector (retail SortedSubPatchList, cf. the landed UnregisterSubPatchForZSorting 0x00B677A0) after a compaction loop
//   that rewrites each patch's +0x100 sorter index and the entry's two flag bits: Ego_r.pdb
//   CEngineLandscapeRenderer::CSubPatchSorterEntry (8 bytes: Patch, AddedThisFrame:1, IsOcclusionBox:1, OcclusionID:30),
//   engine/CEngineLandscapeRenderer.h. It is a POD with no
//   constructor: `_Tp()` value-initialises it with one `xor eax,eax`, the first zero store before the size subtraction and
//   the erase start formed in edx (the 0x0066E6D0 shape); a user zeroing constructor (STLport pair, 0x00639810) puts both
//   stores after the subtraction and the erase start in eax.
// Label correction: catalog "vector<std::pair<CCharString ...>::resize" is propagated across the byte-identical-shaped resize
//   bodies; this one is vector<CEngineLandscapeRenderer::CSubPatchSorterEntry>::resize(n).
// Shape: STLport 4.6 `resize(n) { resize(n, _Tp()); }` with `resize(n, const _Tp& x) { if (n < size()) erase(begin() + n,
//   end()); else insert(end(), n - size(), x); }` and `insert(pos, n, x)` forwarding to the out-of-line _M_fill_insert: the
//   default temporary lives in the `sub esp,8` frame, size() is recomputed after the erase/insert test.
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#include "stlport/fable_containers.h"
#include "engine/CEngineLandscapeRenderer.h"

template void std::vector<CEngineLandscapeRenderer::CSubPatchSorterEntry>::resize(unsigned int);
