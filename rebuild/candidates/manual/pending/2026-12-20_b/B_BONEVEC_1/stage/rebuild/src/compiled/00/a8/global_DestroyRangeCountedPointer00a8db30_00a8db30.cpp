// std::__destroy_aux<CCountedPointer<C3DBone2>*>(first, last, __false_type) -- STLport 4.6 _Destroy over [first, last): each
//   CCountedPointer destructor inlined (release the count block: dec, at zero DeleteFunc(Data) and delete the block; null both words).
// Leaf: ??$__destroy_aux@PAV?$CCountedPointer@VC3DBone2@@@@@std@@YIXPAV?$CCountedPointer@VC3DBone2@@@@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A8DB30, 76 bytes, __fastcall (first ecx, last edx), ret 4. RELOCATION_MATCH.
//   __fastcall through the header's existing FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL opt-in (no per-row flag).
// Identity: element CCountedPointer<C3DBone2>. Its own pick-any family: C3DMesh2::InitialiseBones 0x00A8B990 (agree_pdb) fills a local
//   vector<CCountedPointer<C3DBone2> > bone list with push_back and binds the shared out-of-line destroy 0x00A8DB30 as
//   std::__destroy_aux<CCountedPointer<C3DBone2>*> (reloc_bindings); 0x00A8DDC0 (the growth insert) calls the same 0x00A8DB30 and
//   0x00A8D580 / 0x00A8D5C0, and retail links /OPT:NOICF, so one address is one element type. Ego_d carries
//   vector<CCountedPointer<C3DBone2> >::size and CArray<CCountedPointer<C3DBone2> >::push_back (egod_carved_names.tsv).
//   All shared COMDATs comdat_cmp IDENTICAL to the 0x00A8B990 object.
#define FABLE_RETAIL_GROUP_REMAP_PASS29
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
class C3DBone2;

template void FABLE_FASTCALL std::__destroy_aux<CCountedPointer<C3DBone2> *>(CCountedPointer<C3DBone2> *, CCountedPointer<C3DBone2> *, std::__false_type const &);
