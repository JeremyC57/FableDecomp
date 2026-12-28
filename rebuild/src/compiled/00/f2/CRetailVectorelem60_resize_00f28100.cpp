// std::vector<CArenaWaveDef>::resize(size_type n, const value_type& x) -- shorter: erase the tail; longer: insert copies of x at the end
// Leaf: ?resize@?$vector@VCArenaWaveDef@@V?$allocator@VCArenaWaveDef@@@std@@@std@@QAEXIABVCArenaWaveDef@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F28100, 105 bytes, thiscall, `ret 8`. STLport 4.6 stl/_vector.h. An element has 0x3C bytes.
// Caller: resize(n) of the same vector, 0x00F280A0.
// Callees: erase(first, last) 0x00F28170 and _M_fill_insert 0x00F281E0, both out of line.
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CARENAWAVEDEF_IMPLICIT_DTOR
#include "engine/CArenaCreatureDef.h"
#include "engine/CArenaWaveDef.h"

template void std::vector<CArenaWaveDef>::resize(unsigned int, const CArenaWaveDef&);
