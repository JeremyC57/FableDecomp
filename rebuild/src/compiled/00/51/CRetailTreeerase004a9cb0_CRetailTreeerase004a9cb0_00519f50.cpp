// std::_Destroy<CStaticMapGenerationVisibiilityInfo::CMapDesc>(CMapDesc* p) -- STLport 4.6 _construct.h `_Destroy(_Tp* __pointer) { __pointer->~_Tp(); }` for the world map's
//   CMapDesc: the implicit destructor expanded in line (the set<long> tree clear()s through _M_erase and re-links its header, then the base frees the header node)
// Leaf: ??$_Destroy@UCMapDesc@CStaticMapGenerationVisibiilityInfo@@@std@@YIXPAUCMapDesc@CStaticMapGenerationVisibiilityInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00519F50, 66 bytes, plain `ret`, /O2; the pointer arrives in ecx (the /Gr TU's __fastcall).
// Identity (DEF69, D-NFB17-3 / D-DEF64-7): was the made-up ??1CRetailTree_erase004a9cb0@@QAE@XZ ("a byte-identical copy of the set<long> tree destructor",
//   owner unknown, nothing in retail calls it). The three destructor names with this body are taken (~_Rb_tree<long> 0x004AC140, ~set<long> 0x004AC8A0,
//   ~CMapDesc 0x00517850) and retail folds no identical COMDATs, so the copy has another name. It sits in the world-map TU's block of
//   CMapDesc / CSeaBodyDesc STLport helpers (0x00519EB0 __destroy_aux<CSeaBodyDesc*>, 0x0051AC70 __destroy_aux<CMapDesc*>, 0x0051C470 .. vector<CMapDesc>),
//   whose landed selves are __fastcall (YI: the TU's default convention). __destroy_aux<CMapDesc*> calls _Destroy(&*first) per element and expands it in
//   line; the out-of-line COMDAT of that _Destroy<CMapDesc> is then a fastcall function with exactly this body and no caller: the 0x004DD6F3 pattern
//   (stlport/fable_containers.h FABLE_RETAIL_STLP_DESTROY_FASTCALL, NF398). FableWin.pdb carries exactly this symbol (0x01CE94E0, fastcall YIX): one PDB name set (noted).
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_DESTROY_FASTCALL         // the /Gr TU's _construct.h _Destroy as a __fastcall COMDAT
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"

class CStaticMapGenerationVisibiilityInfo {
public:
    struct CMapDesc {                              // Ego_r.pdb: 16 bytes there (MSVC set); retail STLport set<long> is 12 bytes
        std::set<long> VisibleMaps;                // +0x00
    };
};

template void __fastcall std::_Destroy<CStaticMapGenerationVisibiilityInfo::CMapDesc>(CStaticMapGenerationVisibiilityInfo::CMapDesc*);
