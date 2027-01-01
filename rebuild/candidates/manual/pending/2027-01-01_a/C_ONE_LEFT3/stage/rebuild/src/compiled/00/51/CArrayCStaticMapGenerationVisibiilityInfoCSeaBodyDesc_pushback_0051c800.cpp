// CArray<CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc>::push_back(const CSeaBodyDesc& x) -- put a copy of x at the end, in place while there is room, else through _M_insert_overflow
// Leaf: ?push_back@?$CArray@UCSeaBodyDesc@CStaticMapGenerationVisibiilityInfo@@@@QAEXABUCSeaBodyDesc@CStaticMapGenerationVisibiilityInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0051C800, 78 bytes, thiscall, `ret 4`.
// Calls: CCharString's copy constructor 0x0099EC30, vector<long>'s 0x00514160, vector<CSeaBodyDesc>::_M_insert_overflow 0x0051C110.
// Every class comes from the shared headers.
#define FABLE_RETAIL_STATIC_MAP_VISIBILITY_PASS32
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_CARRAY_PUSHBACK
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CStaticMapGenerationVisibiilityInfo.h"

template void CArray<CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc>::push_back(const CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc&);
