// std::vector<pair<unsigned long,C3DHelperPoint> >::_M_insert_overflow(pair<unsigned long, C3DHelperPoint>* position, const pair<unsigned long, C3DHelperPoint>& x, const __false_type&, unsigned int fill_len, bool atend) -- grow the helper-point vector: allocate max(2*size, size+fill_len) slots, copy the head, fill_len copies of x and (unless appending) the tail, free the old block
// Leaf: ?_M_insert_overflow@?$vector@U?$pair@KVC3DHelperPoint@@@std@@V?$allocator@U?$pair@KVC3DHelperPoint@@@std@@@2@@std@@IAEXPAU?$pair@KVC3DHelperPoint@@@2@ABU32@ABU__false_type@2@I_N@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A33D90, 232 bytes (+ int3 padding), thiscall `ret 14h`.
// Identity: the regrowth of CVectorMap<unsigned long, C3DHelperPoint> (C3DMeshStats::HelperPoints); called by its Insert
//   0x00A34950 and two inlined push_backs (0x00A2F95F, 0x00A346A4). The catalog's
//   "Vector_Reallocate_C3DAnimationStateAlpha" is propagated. Callees: malloc @ 0x00BFEA0E, __uninitialized_copy(first,
//   last, result, const __false_type&) @ 0x00A31FD0, __uninitialized_fill_n(first, n, x, const __false_type&) @ 0x00A32020,
//   free @ 0x00BFEA14.
// Element: pair<unsigned long, C3DHelperPoint> (20 bytes; C3DVector has a user copy constructor, the landed 0x00A32440 model:
//   the single-element construct is five dword moves after placement new's null test).
// Shape: STLport 4.6 `_M_insert_overflow(pos, x, const __false_type&, fill_len, atend)` -- `len = old_size + (max)(old_size,
//   fill_len)` through the reference-returning max (old_size spilled to the push-ecx slot), the malloc allocator's
//   `n != 0 ? malloc(n * sizeof(T)) : 0`, the __false_type temporaries homed in the atend slot, `fill_len == 1` constructing
//   in place, then _M_clear (free when non-null; the trivial destructors vanish) and _M_set. The two tag-taking callees
//   carry same-TU `__declspec(noinline)` bodies that never touch the tag, so VC7.1 homes all three `__false_type()`
//   temporaries on the live `atend` slot (the landed 0x00569E30 / GOTCHAS 0x4ADB50 lever); only _M_insert_overflow is
//   graded.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY                          // 0x00A31FD0
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N                        // 0x00A32020
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#include "stlport/fable_containers.h"
#include "engine/C3DHelperPoint.h"
typedef std::pair<unsigned long, C3DHelperPoint> Entry;
template void std::vector<Entry>::_M_insert_overflow(Entry*, const Entry&, const std::__false_type&, unsigned int, bool);
