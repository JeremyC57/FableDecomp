// std::vector::_M_insert_overflow(pointer position, const value_type& x, const __false_type&, size_type fill_len, bool atend) -- (vector<CCountedPointer<CUnprovenPointee_00b97cb0>>) STLport growth insert for an 8-byte counted-pointer element: allocate size + max(size, fill_len) elements, copy-construct the head, x (once, or fill_len times) and the tail unless atend, destroy and free the old block, adopt the new one
// Leaf: ?_M_insert_overflow@?$vector@V?$CCountedPointer@VCEngineSceneGrid@@@@V?$allocator@V?$CCountedPointer@VCEngineSceneGrid@@@@@std@@@std@@IAEXPAV?$CCountedPointer@VCEngineSceneGrid@@@@ABV3@ABU__false_type@2@I_N@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B97CB0, 218 bytes (+ int3 padding), thiscall, `ret 14h` (five arguments).
// Identity: element `CCountedPointer<CUnprovenPointee_00b97cb0>` (descriptive: the pointee is a placeholder); evidence: its callers are the fill insert 0x00B97E90 (behind two resize bodies) and the push_back 0x00B98000; the destroy helper 0x00B96920 also serves CEngineScene::ResizeGrid, whose Ego_r grid holds map<long, map<long, CCountedPointer<CEngineSceneMap> > >, not a vector.
//   Family F011 (17 byte-identical bodies, one COMDAT per element type): the manifest label "std_vector_realloc_with_fill" is
//   propagated and behavioural. STLport 4.6 vector.c `_M_insert_overflow(pos, x, const __false_type&, fill_len, atend)`
//   (no EH: _STLP_TRY/_STLP_UNWIND are empty) with the three range helpers out of line.
// Callees: malloc 0x00BFEA0E (allocator::allocate), __uninitialized_copy 0x00B95F60 (head and tail), __uninitialized_fill_n
//   0x00B95FA0 (fill_len != 1), __destroy_aux 0x00B96920 (_M_clear's _Destroy), free 0x00BFEA14 (deallocate behind its null
//   test). The helpers are this element type's own COMDATs next to this body and are `__fastcall` in retail (first two
//   arguments in ecx/edx, the value and the tag on the stack, `ret 8` / `ret 4`).
// Shape: `(max)` through its references (`lea ecx,[esp+24h]` / `jb` / `lea ecx,[esp+10h]`), len in ebp, new_start in ebx,
//   the fill_len == 1 placement copy inline (both words, Info->RefCount bumped when set). Every __false_type temporary
//   lands on the atend argument slot (even while atend is still live: the tag is empty and never written); that needs
//   the same-TU noinline helper bodies below -- with bare declarations the first tag gets its own frame byte.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
class CEngineSceneGrid;
typedef CCountedPointer<CEngineSceneGrid> TElement;
template void std::vector<TElement>::_M_insert_overflow(TElement*, const TElement&, const std::__false_type&, unsigned int, bool);
