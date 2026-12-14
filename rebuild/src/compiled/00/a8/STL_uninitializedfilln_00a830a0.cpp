// std::__uninitialized_fill_n(pair<unsigned __int64, list<C2DLineF> >* first, unsigned int n, const pair<unsigned __int64, list<C2DLineF> >& x, const __false_type&) -- copy-construct n (UID, line list) records into raw storage at first and return first + n
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A830A0, 109 bytes (+3 int3 padding), __fastcall (first ecx, n edx; x and the empty tag on the stack, `ret 8`).
// Callers: one, 0x00A84C9A -- the vector's _M_insert_overflow 0x00A84C20 (landed) in the navigation quad-tree TU; the byte twin
//   0x0051A880 is the same instantiation in the CNavigationLayer TU.
// Callees: malloc 0x00BFEA0E (the list's 0x18-byte header node), list<C2DLineF>::_M_insert_dispatch(iterator,
//   const_iterator, const_iterator, const __false_type&) 0x005152C0.
// Element: the 16-byte (unsigned __int64 key, list<C2DLineF>) record of Ego_r.pdb CNavigationLayer's CVectorMap (retail
//   STLport list = one header-node pointer, node 0x18 bytes: next, prev, the 16-byte C2DLineF).
// Label: catalog "vector<unsigned __int64>::_Ufill" is propagated across the byte-identical-shaped STLport helpers.
// Shape: STLport 4.6 __uninitialized_fill_n verbatim (unsigned n so `jbe`, the count spilled to the `push ecx` frame word)
//   with the pair's memberwise copy inline: the key as two dwords, then list's copy constructor -- `_List_base(a)` nulls
//   the node word before the malloc and self-links the header, then `insert(begin(), x.begin(), x.end())` forwards to the
//   out-of-line _M_insert_dispatch: the iterator has a user copy constructor so `pos` is built in its argument slot, the
//   const_iterators are pushed as plain words and the empty __false_type temporary is homed in the dead `x` slot (as the
//   landed __uninitialized_copy 0x00A82730 of the same list).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00a7a8d0/respell/00a830a0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$__uninitialized_fill_n@PAU?$pair@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@std@@IU12@@std@@YIPAU?$pair@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@0@PAU10@IABU10@ABU__false_type@0@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C2DLineF.h"

typedef std::list<C2DLineF> Lines;
typedef std::pair<unsigned __int64, Lines> Entry;
template Entry* FABLE_FASTCALL std::__uninitialized_fill_n(Entry*, unsigned int, const Entry&, const std::__false_type&);
