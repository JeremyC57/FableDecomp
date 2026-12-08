// std::__copy_backward(std::set<unsigned long,std::less<unsigned long>,std::allocator<unsigned long> >* first, std::set<unsigned long,std::less<unsigned long>,std::allocator<unsigned long> >* last, std::set<unsigned long,std::less<unsigned long>,std::allocator<unsigned long> >* result, std::random_access_iterator_tag const&, int*) -- STLport 4.6 _algobase.h: random-access counted backward copy `for (n = last - first; n > 0; --n) *--result = *--last`, return the moved-back result
// Leaf: ??$__copy_backward@PAUCMapDesc@CStaticMapGenerationVisibiilityInfo@@PAU12@H@std@@YIPAUCMapDesc@CStaticMapGenerationVisibiilityInfo@@PAU12@00ABUrandom_access_iterator_tag@0@PAH@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00517430, 66 bytes, /Gr `__fastcall` TU (first argument ecx, second edx, the rest on the stack), `ret 0xc`.
// Identity (NFB14 mapdesc, acctB_b12a17 + R-NFB13-3): the element is CStaticMapGenerationVisibiilityInfo::CMapDesc = { set<long> VisibleMaps }
//   (Ego_r.pdb layout; both PDB sets instantiate vector<CMapDesc> (Ego_r resize / reserve / _Destroy_range, FableWin resize / clear / ~vector) and
//   no PDB set has a vector of set<long>; the only caller chain ends in CWorldMap::BuildStaticMapGenerationVisibilityInfo 0x00507070, whose
//   info.Maps is CArray<CMapDesc>). The element's tree is the set<long> one: erase 0x004A9CB0, _M_copy 0x005114F0, operator= 0x00512CE0.
//   Was the set<unsigned long> spelling (the set<unsigned long> vector is the particle family 0x00AE7880 / 0x00AE76E0).
// Identity: caller 00518f60 std::__copy_backward_ptrs<std::set<unsigned long, std::less<unsigned long>, std::allocator<unsigned long>>>; caller 0051c920 std::vector<std::set<unsigned long, std::less<unsigned long>, std::allocator<unsigned long>>, std::allocator<std::set<unsigned long, std::less<unsigned long>, std::allocator<unsigned long>>>>::_M_fill_insert; binder ??$__copy_backward@PAV?$set@KU?$less@K@std@@V?$allocator@K@2@@std@@PAV12@H@std@@YIPAV?$set@KU?$less@K@std@@V?$allocator@K@2@@0@PAV10@00ABUrandom_access_iterator_tag@0@PAH@Z
// Body: the STLport 4.6 template from the shared model rebuild/include/stlport/fable_containers.h, explicitly instantiated over std::set<unsigned long,std::less<unsigned long>,std::allocator<unsigned long>>.
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
class CStaticMapGenerationVisibiilityInfo {                // Ego_r.pdb: Maps +0x00, SeaBodies +0x10, EstimatedMaxCameraHeightAboveLandscape +0x20
public:
    struct CMapDesc {                                      // Ego_r.pdb / FableWin.pdb: 12 bytes, one member (spelling `Visibiility`: both PDB sets)
        std::set<long> VisibleMaps;                        // +0x00
    };
};
typedef CStaticMapGenerationVisibiilityInfo::CMapDesc TMapDesc_00517430;
template TMapDesc_00517430* std::__copy_backward<TMapDesc_00517430*,TMapDesc_00517430*,int >(TMapDesc_00517430*, TMapDesc_00517430*, TMapDesc_00517430*, std::random_access_iterator_tag const&, int*);
