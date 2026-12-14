#ifndef FABLE_ENGINE_CSTATICMAPGENERATIONVISIBIILITYINFO_H
#define FABLE_ENGINE_CSTATICMAPGENERATIONVISIBIILITYINFO_H
#ifdef FABLE_RETAIL_STATIC_MAP_VISIBILITY_PASS32
#include "engine/CArray.h"
#include "stlport/fable_map.h"
#include "fable_string.h"

// Original PDB spelling, including the doubled i in Visibiility.
class CStaticMapGenerationVisibiilityInfo {
public:
    struct CMapDesc {
        std::set<long> VisibleMaps;
#ifdef FABLE_RETAIL_STATIC_MAP_DESC_DESTRUCTOR_DECL_PASS33
        // The vector insertion unit calls the separate destructor at 00517850.
        ~CMapDesc();
#endif
    };
    struct CSeaBodyDesc {
        CCharString Identifier;
        CArray<long> Maps;
    };
    CArray<CMapDesc> Maps;
    CArray<CSeaBodyDesc> SeaBodies;
    float EstimatedMaxCameraHeightAboveLandscape;
};

// 00518C00 independently owns this STLport instantiation and expands the
// contained long-vector copies. The world map caller invokes it out of line.
namespace std {
template<> CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc* FABLE_FASTCALL
__uninitialized_copy(CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc*,
                     CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc*,
                     CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc*,
                     const __false_type&);
}
#endif
#endif
