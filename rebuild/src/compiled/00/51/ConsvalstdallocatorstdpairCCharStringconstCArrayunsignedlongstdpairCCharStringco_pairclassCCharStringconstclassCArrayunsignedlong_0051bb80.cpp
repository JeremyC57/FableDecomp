// Leaf: ??$_Construct@VCNavigationLayerUpdate@CNavigationAreaUpdate@@V12@@std@@YIXPAVCNavigationLayerUpdate@CNavigationAreaUpdate@@ABV12@@Z
// _Cons_val for std::allocator<std::pair<CCharString const,CArray<unsigned long> > >
// Copy-constructs a pair at *self from source *src.
// Retail 0x0051bb80: __fastcall(self in ecx, src in edx)
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_PASS22_FLARE_ABI
#include "engine/CNavigationAreaUpdate.h"
typedef CNavigationAreaUpdate::CSwitchableBlockage CSwitchableBlockage;
typedef CNavigationAreaUpdate::CNavigationLayerUpdate CNavigationLayerUpdate;
extern template std::vector<C2DLineF>::vector(const std::vector<C2DLineF>&);                         // 0x00514EB0
extern template std::vector<CSwitchableBlockage>::vector(const std::vector<CSwitchableBlockage>&);   // 0x0051B4C0
template void __fastcall std::_Construct(CNavigationLayerUpdate*, const CNavigationLayerUpdate&);
