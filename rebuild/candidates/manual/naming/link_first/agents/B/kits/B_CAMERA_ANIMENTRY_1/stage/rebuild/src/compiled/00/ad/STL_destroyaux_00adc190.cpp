// std::__destroy_aux(CVertexGroupBlock* first, CVertexGroupBlock* last, const __false_type&) -- destroy a run of vertex-group blocks: each one's group -> index map (nodes, header) then its group vector storage
// Flags: /Gr
// Leaf: ??$__destroy_aux@PAVCVertexGroupBlock@@@std@@YIXPAVCVertexGroupBlock@@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ADC190, 0x8D bytes, __fastcall (first ecx, last edx), `ret 4` (the
// __false_type reference).
// Identity: the 0x18-byte element is Ego_r.pdb CVertexGroupBlock (Groups vector<unsigned long> +0, GroupToIndexMap
// map<unsigned long, long> +0xC; header +0xC, count +0x10) whose tree erase 0x004507A1 is the one the landed
// CVertexGroupBlockOptimiser::CalcCurrentBlockSegments 0x00AD9B20 calls. Catalog
// "LTextTreeWalkThrough_DestroyRange" is propagated.
// Callees: _Rb_tree<unsigned long, pair<const unsigned long, long>, ...>::_M_erase(node) @ 0x004507A1 (thiscall, the
// right subtrees), free @ 0x00BFEA14 (nodes, the tree header, the vector storage).
// Shape: STLport `for (; first != last; ++first) _Destroy(&*first);` -- ~CVertexGroupBlock runs ~map
// (`~_Rb_tree() { clear(); }` with the top level of the recursive `_M_erase` inlined: `while (x) { _M_erase(right(x));
// y = left(x); deallocate(x); x = y; }`, the header reset, then `~_Rb_tree_base` frees the header) and then
// ~vector (`if (start) free(start)`). `last` lives in the `push ecx` frame word across the loop.
// Port: shared stlport/fable_map.h, stlport/fable_containers.h and engine/CVertexGroupBlock.h in the form of landed 0x00ADD020 and 0x00A96DA0.
//   FABLE_RETAIL_STLP_TREE_ULONG_LONG_SIZE_OWNER gives the copies of the map<unsigned long, long> tree members the size bodies of their homes.
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_STLP_TREE_ULONG_LONG_SIZE_OWNER
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CVERTEXGROUPBLOCK_MEMBERS
#define FABLE_RETAIL_CVERTEXGROUPBLOCK_DTOR_INLINE
#include "engine/CArray.h"
#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
#include "engine/CVertexGroupBlock.h"

template void __fastcall std::__destroy_aux(CVertexGroupBlock*, CVertexGroupBlock*, const std::__false_type&);
