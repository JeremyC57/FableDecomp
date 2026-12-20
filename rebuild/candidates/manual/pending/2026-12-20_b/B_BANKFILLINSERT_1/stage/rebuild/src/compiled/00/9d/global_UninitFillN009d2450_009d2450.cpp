// std::uninitialized_fill_n(CBankFile::CRuntimeData* first, unsigned int n, const CBankFile::CRuntimeData& x) -- copy-construct n copies of x into raw storage at first, return the end
// Leaf: ??$uninitialized_fill_n@PAVCRuntimeData@CBankFile@@IV12@@std@@YIPAVCRuntimeData@CBankFile@@PAV12@IABV12@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009D2450, 52 bytes, __fastcall (first ecx, n edx, the value reference on the stack), `ret 4`.
// Identity: its only call site is 0x009D3AE8 in vector<CBankFile::CRuntimeData>::_M_fill_insert 0x009D3A20 (STLport 4.6 stl/_vector.c
//   `uninitialized_fill_n(_M_finish, n - elems_after, x_copy)`); the instance follows from its caller (0x009D4010 resize, proven).
//   STLport spelling, in no PDB set (both PDBs are Dinkumware builds).
// Body: the shared stlport/fable_containers.h template (FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE, the opt-in set of its caller),
//   explicitly instantiated over CBankFile::CRuntimeData (engine/CBankFile.h): __uninitialized_fill_n(..., __false_type) expands in
//   place (the placement-new null test on each slot, the 12-byte copy through ebx); the loop head is padded (/O2).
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
template CRuntimeData* __fastcall std::uninitialized_fill_n<CRuntimeData*, unsigned int, CRuntimeData>(CRuntimeData*, unsigned int, const CRuntimeData&);
