// std::__copy_backward(CBankFile::CRuntimeData* first, CBankFile::CRuntimeData* last, CBankFile::CRuntimeData* result, const random_access_iterator_tag&, int*) -- counted backward copy, returns the moved-back result
// Leaf: ??$__copy_backward@PAVCRuntimeData@CBankFile@@PAV12@H@std@@YIPAVCRuntimeData@CBankFile@@PAV12@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009D1D40, 76 bytes, __fastcall (first ecx, last edx, result + the tag + the Distance* on the
//   stack), `ret 0Ch`.
// Identity: its only call site is 0x009D3ABB in vector<CBankFile::CRuntimeData>::_M_fill_insert 0x009D3A20 (STLport 4.6
//   __copy_backward_ptrs(..., __false_type) -> __copy_backward(first, last, result, random_access_iterator_tag(), (int*)0)); the
//   instance follows from its caller (0x009D4010 resize, proven). STLport spelling, in no PDB set (both PDBs are Dinkumware builds).
// Body: the shared stlport/fable_containers.h template (FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD + COPY_BACKWARD_NOINLINE, the
//   opt-in set of its caller), explicitly instantiated over CBankFile::CRuntimeData (engine/CBankFile.h):
//   `for (n = last - first; n > 0; --n) *--result = *--last;` with the 12-byte POD copy as a block move.
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_GROUP_REMAP_PASS29
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CArray.h"
#include "engine/CPackedUIntArray.h"
#define FABLE_RETAIL_CBANKFILE_FILENAMEINDICES
#define FABLE_RETAIL_CBANKFILE_CRUNTIMEDATA_CTOR
#include "engine/CBankFile.h"

typedef CBankFile::CRuntimeData CRuntimeData;
template CRuntimeData* __fastcall std::__copy_backward<CRuntimeData*, CRuntimeData*, int>(CRuntimeData*, CRuntimeData*, CRuntimeData*, const std::random_access_iterator_tag&, int*);
