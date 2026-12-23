// std::vector<CQuickDrawTriInfo>::_M_insert_overflow(position, x, tag, n, atEnd) -- STLport growth: a new block, the head, n copies of x, the tail unless atEnd; the old block goes
// Leaf: ?_M_insert_overflow@?$vector@VCQuickDrawTriInfo@@V?$allocator@VCQuickDrawTriInfo@@@std@@@std@@IAEXPAVCQuickDrawTriInfo@@ABV3@ABU__false_type@2@I_N@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x009E1750, 243 bytes, thiscall, `ret 14h`.
// Identity: STLport 4.6 stl/_vector.c. The 60-byte element is copied by CQuickDrawTriInfo's constructor 0x009DE890 (Ego_r.pdb); called by
//   the vector's push_back 0x009E1870 and by CRenderManager2D's six Add members.
// Callees: malloc, the element constructor, __uninitialized_copy 0x009E11A0 (__fastcall: the unit is /Gr), _M_clear 0x009E1650.
// Text: the shared STLport and CQuickDrawTriInfo headers.
#define FABLE_RETAIL_CQUICKDRAWTRIINFO_COPY
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C2DBoxF.h"
#include "engine/CQuickDrawTriInfo.h"

template void std::vector<CQuickDrawTriInfo>::_M_insert_overflow(CQuickDrawTriInfo*, const CQuickDrawTriInfo&, const std::__false_type&,
    unsigned int, bool);
