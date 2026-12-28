// std::vector<CBankFile::CRuntimeData>::resize(size_type n, const value_type& x) -- shorter: erase the tail; longer: insert copies of x at the end
// Leaf: ?resize@?$vector@VCRuntimeData@CBankFile@@V?$allocator@VCRuntimeData@CBankFile@@@std@@@std@@QAEXIABVCRuntimeData@CBankFile@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009D4010, 87 bytes, thiscall, `ret 8`. STLport 4.6 stl/_vector.h.
// Caller: CBankFile::AllocateBuffers 0x009CEAE0.
// Callees: __copy 0x009D1C30 (__fastcall; from the expanded erase) and _M_fill_insert 0x009D3A20, both out of line.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CArray.h"
#include "engine/CPackedUIntArray.h"
#define FABLE_RETAIL_CBANKFILE_FILENAMEINDICES
#define FABLE_RETAIL_CBANKFILE_CRUNTIMEDATA_CTOR
#include "engine/CBankFile.h"

template void std::vector<CBankFile::CRuntimeData>::resize(unsigned int, const CBankFile::CRuntimeData&);
