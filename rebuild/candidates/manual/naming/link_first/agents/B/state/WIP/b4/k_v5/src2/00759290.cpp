// Leaf: ?_M_fill_insert@?$vector@U?$pair@W4EBodyLocation@@VCEntry@CWoundMorphs@@@std@@V?$allocator@U?$pair@W4EBodyLocation@@VCEntry@CWoundMorphs@@@std@@@2@@std@@QAEXPAU?$pair@W4EBodyLocation@@VCEntry@CWoundMorphs@@@2@IABU32@@Z
// Flags: /Gr
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CWoundMorphs.h"
template void std::vector<std::pair<EBodyLocation, CWoundMorphs::CEntry>, std::allocator<std::pair<EBodyLocation, CWoundMorphs::CEntry> > >::_M_fill_insert(std::pair<EBodyLocation, CWoundMorphs::CEntry> *, unsigned int, std::pair<EBodyLocation, CWoundMorphs::CEntry> const &);
