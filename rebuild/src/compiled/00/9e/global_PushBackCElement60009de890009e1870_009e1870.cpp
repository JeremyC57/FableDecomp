// std::vector<CQuickDrawTriInfo>::push_back(const CQuickDrawTriInfo& x) -- copy x at the end, or grow through _M_insert_overflow
// Leaf: ?push_back@?$vector@VCQuickDrawTriInfo@@V?$allocator@VCQuickDrawTriInfo@@@std@@@std@@QAEXABVCQuickDrawTriInfo@@@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x009E1870, 59 bytes, thiscall, `ret 4`.
// Identity: STLport 4.6 stl/_vector.h; Ego_r.pdb and FableWin.pdb ?push_back@?$vector@VCQuickDrawTriInfo@@... (lib_render_manager_2d.obj).
// Callees: CQuickDrawTriInfo's copy constructor 0x009DE890, _M_insert_overflow 0x009E1750 (the same unit, /Gr).
#define FABLE_RETAIL_CQUICKDRAWTRIINFO_COPY
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C2DBoxF.h"
#include "engine/CQuickDrawTriInfo.h"

template void std::vector<CQuickDrawTriInfo>::push_back(const CQuickDrawTriInfo&);
