// std::vector<CArray<unsigned short> >::push_back(const CArray<unsigned short>& x) -- STLport 4.6: copy in place, or grow by one
// Leaf: ?push_back@?$vector@V?$CArray@G@@V?$allocator@V?$CArray@G@@@std@@@std@@QAEXABV?$CArray@G@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F3FAA0, 59 bytes, thiscall, `ret 4`.
// Identity: the growth callee 0x00F3F890 is landed as _M_insert_overflow of this vector, and the element copy is vector<unsigned short>'s 0x00A87090.
//   Was a stand-in on a 12-byte record. The empty __false_type temporary lives in the dead argument slot.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "engine/CArray.h"

template void std::vector<CArray<unsigned short> >::push_back(const CArray<unsigned short>&);
