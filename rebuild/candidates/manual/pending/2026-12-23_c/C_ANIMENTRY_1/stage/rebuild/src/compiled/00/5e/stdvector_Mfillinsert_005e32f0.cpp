// std::vector::_M_fill_insert(pair<unsigned long, CAnimationEntry>* position, unsigned int n, const pair& x) -- STLport insert of n copies of a CRC-keyed animation entry: slide the tail inside the spare capacity, or grow through _M_insert_overflow
// Leaf: ?_M_fill_insert@?$vector@U?$pair@KVCAnimationEntry@@@std@@V?$allocator@U?$pair@KVCAnimationEntry@@@std@@@2@@std@@QAEXPAU?$pair@KVCAnimationEntry@@@2@IABU32@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005E32F0, 339 bytes (337 without padding), thiscall `ret 0Ch`. Callers: the
//   insert(pos, n, x) jmp thunk 0x005E3710 and vector<pair<unsigned long, CAnimationEntry> >::resize(n, x) 0x005E39E0
//   (`call` at 0x005E3A3F; landed resize(n) 0x005E3C60 forwards to it) -- CAnimationSet::Anims' element.
// Callees (`__fastcall`, COMDAT-folded across 20-byte element types, hence their propagated labels):
//   __uninitialized_copy(.., const __false_type&) 0x005E16F0, __copy_backward(.., const random_access_iterator_tag&,
//   int*) 0x005E0E70, __uninitialized_fill_n(.., const __false_type&) 0x005E1740 (landed), fill 0x005E1820 (landed),
//   _M_insert_overflow(.., const __false_type&, n, atend) 0x005E31F0 (landed; atend defaulted false: `push 0`); x_copy's
//   destructor is the inlined counted release (`dec [ecx+4] ; jne ; call [vt+4]`).
// Label correction: the catalog "std_Vector_Resize" -- this is STLport 4.6 `_M_fill_insert` (resize is 0x005E39E0).
// Shape: STLport 4.6 `_M_fill_insert` verbatim; x_copy is a 20-byte frame copy (add-ref inline); the helpers' bodies are
//   visible and out of line, which lets VC7.1 home the empty tags and `old_finish - n` / `n - elems_after` in the dead n slot;
//   the two branches' first tag push is hoisted above the branch, the two `fill` calls tail-merge.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_CANIMATIONENTRY_SIZE_BODIES
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"
typedef std::pair<unsigned long, CAnimationEntry> CEntryPair;   // the element of CAnimationSet::Anims, 0x14 bytes
template void std::vector<CEntryPair>::_M_fill_insert(CEntryPair*, unsigned int, const CEntryPair&);
