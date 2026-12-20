// std::vector<CBankFile::CRuntimeData>::_M_fill_insert(CRuntimeData* position, unsigned int n, const CRuntimeData& x) -- STLport 4.6: insert n copies of x at position, preserving the old tail (through _M_insert_overflow when the capacity is short)
// Flags: /O2 /Oy /W3
// Leaf: ?_M_fill_insert@?$vector@VCRuntimeData@CBankFile@@V?$allocator@VCRuntimeData@CBankFile@@@std@@@std@@IAEXPAVCRuntimeData@CBankFile@@IABV34@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009D3A20, thiscall, `ret 0Ch`; its only call site is 0x009D405D in
//   vector<CBankFile::CRuntimeData>::resize 0x009D4010 (proven, bound; reached from CBankFile::AllocateBuffers 0x009CEAE0 /
//   AddEntryMultipleFiles 0x009CE5E0), which binds the protected IAEX spelling (its landed model declares _M_fill_insert protected).
// Identity: STLport 4.6 stl/_vector.c vector<T>::_M_fill_insert (descriptive-by-library: retail is STLport, both PDBs are Dinkumware
//   builds). The element is CBankFile::CRuntimeData (12 bytes, Ego_r.pdb; a class: FableWin ??0CRuntimeData@CBankFile@@QAE@XZ), the
//   same instance as its siblings _M_insert_overflow 0x009D3580 and __uninitialized_copy 0x009D23F0 (both already on CRuntimeData).
// Port (account B link-first, B_BANKFILLINSERT_1): the row-local N009d3a20 model (Element, vector, five noinline helper stand-ins) is
//   replaced by stlport/fable_containers.h's vector body over engine/CBankFile.h's CRuntimeData, with the opt-in set of the landed
//   sibling 0x00AD85D0 (same five out-of-line __fastcall helpers: __uninitialized_copy 0x009D23F0 `ret 8`, __copy_backward 0x009D1D40
//   `ret 0Ch`, fill 0x009D1BB0 `ret 4`, uninitialized_fill_n 0x009D2450 `ret 4`; _M_insert_overflow 0x009D3580 declaration-only) plus
//   FABLE_RETAIL_GROUP_REMAP_PASS29 for the protected _M_fill_insert access 0x009D4010 binds (in this header-only use it changes nothing
//   else: the two inline uninitialized_fill_n forms it also touches are not the ones the NOINLINE opt-in selects).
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

template void std::vector<CBankFile::CRuntimeData>::_M_fill_insert(CBankFile::CRuntimeData*, unsigned int, const CBankFile::CRuntimeData&);
