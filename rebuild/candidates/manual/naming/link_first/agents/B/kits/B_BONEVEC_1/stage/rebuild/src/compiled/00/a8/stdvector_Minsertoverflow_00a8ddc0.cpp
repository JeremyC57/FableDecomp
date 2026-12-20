// std::vector<CCountedPointer<C3DBone2> >::_M_insert_overflow(pos, x, __false_type, fill_len, atend) -- STLport 4.6 growth insert:
//   allocate size + max(size, fill_len) elements, copy the head, x (once or fill_len times) and the tail unless atend through the
//   out-of-line uninitialized helpers, destroy and free the old block, adopt the new one.
// Leaf: ?_M_insert_overflow@?$vector@V?$CCountedPointer@VC3DBone2@@@@V?$allocator@V?$CCountedPointer@VC3DBone2@@@@@std@@@std@@IAEXPAV?$CCountedPointer@VC3DBone2@@@@ABV3@ABU__false_type@2@I_N@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A8DDC0, 218 bytes, thiscall, ret 14h. RELOCATION_MATCH.
// Identity: element CCountedPointer<C3DBone2>. Its own pick-any family: C3DMesh2::InitialiseBones 0x00A8B990 (agree_pdb) fills a local
//   vector<CCountedPointer<C3DBone2> > bone list with push_back and binds the shared out-of-line destroy 0x00A8DB30 as
//   std::__destroy_aux<CCountedPointer<C3DBone2>*> (reloc_bindings); 0x00A8DDC0 (the growth insert) calls the same 0x00A8DB30 and
//   0x00A8D580 / 0x00A8D5C0, and retail links /OPT:NOICF, so one address is one element type. Ego_d carries
//   vector<CCountedPointer<C3DBone2> >::size and CArray<CCountedPointer<C3DBone2> >::push_back (egod_carved_names.tsv).
//   All shared COMDATs comdat_cmp IDENTICAL to the 0x00A8B990 object.
// Callees: malloc 0x00BFEA0E, __uninitialized_copy 0x00A8D580 (twice), __uninitialized_fill_n 0x00A8D5C0, __destroy_aux 0x00A8DB30,
//   free 0x00BFEA14 (__fastcall helpers: /Gr TU, as the binder).
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
class C3DBone2;

template void std::vector<CCountedPointer<C3DBone2>, std::allocator<CCountedPointer<C3DBone2> > >::_M_insert_overflow(CCountedPointer<C3DBone2> *, CCountedPointer<C3DBone2> const &, std::__false_type const &, unsigned int, bool);
