// CVectorMap<unsigned long, CRandomAppearanceMorph::CTextureMorph>::Insert(const unsigned long& key, const CTextureMorph& value) -- append the pair (key, value) and mark the map unsorted
// Leaf: ?Insert@?$CVectorMap@KVCTextureMorph@CRandomAppearanceMorph@@V?$CKeyPairCompareLess@KVCTextureMorph@CRandomAppearanceMorph@@@@@@QAEXABKABVCTextureMorph@CRandomAppearanceMorph@@@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0086D6C0, 114 bytes, thiscall, `ret 8`.
// Identity (proven): its grow callee 0x0086CB30 is vector<pair<unsigned long, CRandomAppearanceMorph::CTextureMorph> >::_M_insert_overflow (family L072); FableWin.pdb's name set holds ?Insert@?$CVectorMap@KVCTextureMorph@CRandomAppearanceMorph@@...@@QAEXABKABVCTextureMorph@CRandomAppearanceMorph@@@Z; no direct caller.
// Callee: the vector's _M_insert_overflow 0x0086CB30.
// Text: the shared CVectorMap header. The unit is /Gr: the grow member 0x0086CB30 takes its helper's first two arguments in ecx and edx.
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "engine/CRandomAppearanceMorph.h"

template void CVectorMap<unsigned long, CRandomAppearanceMorph::CTextureMorph,
    CKeyPairCompareLess<unsigned long, CRandomAppearanceMorph::CTextureMorph> >::Insert(const unsigned long& key, const CRandomAppearanceMorph::CTextureMorph& value);
