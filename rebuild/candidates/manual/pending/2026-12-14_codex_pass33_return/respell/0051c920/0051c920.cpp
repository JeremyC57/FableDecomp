// Leaf: ?_M_fill_insert@?$vector@UCMapDesc@CStaticMapGenerationVisibiilityInfo@@V?$allocator@UCMapDesc@CStaticMapGenerationVisibiilityInfo@@@std@@@std@@QAEXPAUCMapDesc@CStaticMapGenerationVisibiilityInfo@@IABU34@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_STATIC_MAP_DESC_DESTRUCTOR_DECL_PASS33
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STATIC_MAP_VISIBILITY_PASS32
#define FABLE_RETAIL_STLP_SET_COPY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_PASS22_COPY_BACKWARD_FASTCALL
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/CArray.h"
#include "engine/CStaticMapGenerationVisibiilityInfo.h"

typedef CStaticMapGenerationVisibiilityInfo::CMapDesc MapDesc;
namespace std {
template<> MapDesc* __fastcall __copy_backward(MapDesc*, MapDesc*, MapDesc*,
    const random_access_iterator_tag&, int*);
}
template void std::vector<MapDesc>::_M_fill_insert(MapDesc*, unsigned int, const MapDesc&);
