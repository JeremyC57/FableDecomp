// std::fill(CBankFile::CRuntimeData* first, CBankFile::CRuntimeData* last, const CBankFile::CRuntimeData& val) -- assign val to every element of [first, last)
// Leaf: ??$fill@PAVCRuntimeData@CBankFile@@V12@@std@@YIXPAVCRuntimeData@CBankFile@@0ABV12@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009D1BB0, 49 bytes, `ret 4`: __fastcall (first ecx, last edx, the value reference on the stack).
// Identity: its only call sites are 0x009D3ACA and 0x009D3B27 in vector<CBankFile::CRuntimeData>::_M_fill_insert 0x009D3A20 (the
//   instance its caller 0x009D4010 vector<CBankFile::CRuntimeData>::resize proves; /OPT:NOICF keeps every instance apart), so the
//   instance is fill<CBankFile::CRuntimeData*, CBankFile::CRuntimeData>. The former pair<unsigned long, CSoundPair> spelling (a
//   FableWin.pdb name chosen by body shape; the retail body is equal to several 12-byte fills) had no binder.
// Body: STLport 4.6 stl/_algobase.h fill, the shared stlport/fable_containers.h template (FABLE_RETAIL_STLP_FILL_NOINLINE, the opt-in
//   set of its caller 0x009D3A20), explicitly instantiated over CBankFile::CRuntimeData (engine/CBankFile.h). The trivial 12-byte copy
//   assignment is a block move through esi / edi / ebx; the loop head is aligned behind a `jmp` (/O2).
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
template void __fastcall std::fill<CRuntimeData*, CRuntimeData>(CRuntimeData*, CRuntimeData*, const CRuntimeData&);
