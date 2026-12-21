// std::__uninitialized_copy<CCountedPointer<C3DBone2>*, CCountedPointer<C3DBone2>*>(first, last, result, __false_type) -- STLport 4.6
//   copy-construct counted pointers into raw storage (count bump inlined), return the advanced destination.
// Leaf: ??$__uninitialized_copy@PAV?$CCountedPointer@VC3DBone2@@@@PAV1@@std@@YIPAV?$CCountedPointer@VC3DBone2@@@@PAV1@00ABU__false_type@0@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A8D580, 50 bytes, __fastcall, ret 8. MATCH.
// Identity: element CCountedPointer<C3DBone2>. Its own pick-any family: C3DMesh2::InitialiseBones 0x00A8B990 (agree_pdb) fills a local
//   vector<CCountedPointer<C3DBone2> > bone list with push_back and binds the shared out-of-line destroy 0x00A8DB30 as
//   std::__destroy_aux<CCountedPointer<C3DBone2>*> (reloc_bindings); 0x00A8DDC0 (the growth insert) calls the same 0x00A8DB30 and
//   0x00A8D580 / 0x00A8D5C0, and retail links /OPT:NOICF, so one address is one element type. Ego_d carries
//   vector<CCountedPointer<C3DBone2> >::size and CArray<CCountedPointer<C3DBone2> >::push_back (egod_carved_names.tsv).
//   All shared COMDATs comdat_cmp IDENTICAL to the 0x00A8B990 object.
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
class C3DBone2;

template CCountedPointer<C3DBone2> * __fastcall std::__uninitialized_copy<CCountedPointer<C3DBone2> *, CCountedPointer<C3DBone2> *>(CCountedPointer<C3DBone2> *, CCountedPointer<C3DBone2> *, CCountedPointer<C3DBone2> *, std::__false_type const &);
