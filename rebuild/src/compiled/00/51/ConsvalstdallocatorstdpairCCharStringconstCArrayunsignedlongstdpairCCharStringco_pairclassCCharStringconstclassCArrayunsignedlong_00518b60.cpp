// std::_Construct(CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc* p, const CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc& value) -- copy-construct one element in place (STLport stl/_construct.h)
// Leaf: ??$_Construct@UCSeaBodyDesc@CStaticMapGenerationVisibiilityInfo@@U12@@std@@YIXPAUCSeaBodyDesc@CStaticMapGenerationVisibiilityInfo@@ABU12@@Z
// Retail: Fable.exe @ 0x00518B60, __fastcall (p in ecx, value in edx), nothing for a null p.
// Name: FableWin.pdb has std::_Construct of this class in world_map.obj (0x01CE9500). The two rows after 0x00518B80 are __uninitialized_copy 0x00518C00 and __uninitialized_fill_n 0x00518C90 of it.
// Copies the identifier, then the CArray<long> of maps (std::vector<long>(const std::vector<long>&) @ 0x00514160). Callee: CCharString::CCharString(const CCharString&) @ 0x0099EC30.
// Form: explicit instantiation of the shared STLport header on the real element type.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STATIC_MAP_VISIBILITY_PASS32
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "fable_string.h"
#include "engine/CStaticMapGenerationVisibiilityInfo.h"
template void __fastcall std::_Construct(CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc*, const CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc&);
