// std::vector<list<C2DLineF> >::resize(unsigned int newSize) -- resize a navigation layer's per-cell line-list array: erase the surplus lists, or append empty lists up to the new size
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A85240, 112 bytes, thiscall `ret 4`.
// Identity: the only caller 0x00A7A613 is CNavQuadTree::InitialiseLines 0x00A7A5E0, whose landed source calls it as the line
//   lists' EnsureCapacity(width * height); the callees are this vector's erase 0x00A84090 and _M_fill_insert 0x00A84690.
//   The catalog's "Vector_EnsureCapacity_TreeLines" is descriptive.
// Callees: malloc 0x00BFEA0E (the default list's sentinel), erase(first, last) 0x00A84090, _M_fill_insert(pos, n, x)
//   0x00A84690, _List_base<C2DLineF>::~_List_base 0x005127A0 (list's `~list() {}` inline).
// Shape: STLport `resize(n) { resize(n, _Tp()); }` with `resize(n, x) { if (n < size()) erase(begin() + n, end()); else
//   insert(end(), n - size(), x); }` inline: the default list temporary lives in the `push ecx` frame word (sentinel
//   malloc'd and self-linked, the proxy's zero store dropped), and its destructor runs on both exits. The same-TU
//   noinline stand-ins for ~list and _M_fill_insert keep the temporary from being address-exposed (with declarations
//   only VC7.1 keeps the dead proxy zero store, as in the parked CVectorMap::Insert 0x00A852B0).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Same-TU bodies for ~_List_base 0x005127A0 (the STLport clear + free, the landed self row's body) and a stand-in for
//   _M_fill_insert 0x00A84690 (simplified; only its visibility matters): they do not let the temporary's address escape, so VC7.1
//   drops the proxy's dead zero store as retail.
//   NF246 (2026-11-22, the 0x005127A0 family, nf243 NOTES section 2): in-place respelling of the row-local list model: the same-TU
//   destructor moves from `list` (a 50-byte simplified stand-in, NEQ) to `_List_base` with the STLport clear + free body (the old
//   0x005127A0 model's statements, re-reading the sentinel after each free): the temporary's destructor call binds
//   ??1?$_List_base@VC2DLineF@@..@std@@QAE@XZ at 0x005127A0 and the copy equals it (62 bytes); list's implicit ~list is the
//   5-byte jmp (0x00514280). No class token added.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00a7a8d0/respell/00a85240 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?resize@?$vector@V?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@V?$allocator@V?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@2@@std@@QAEXI@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_LIST_ASSIGN_POPBACK_DECL
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C2DLineF.h"

typedef std::list<C2DLineF> Lines;
template void std::vector<Lines>::resize(unsigned int);
