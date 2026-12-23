// Leaf: ??$fill@PAU?$pair@W4EBodyLocation@@VCEntry@CWoundMorphs@@@std@@U12@@std@@YIXPAU?$pair@W4EBodyLocation@@VCEntry@CWoundMorphs@@@0@0ABU10@@Z
// Flags: /Gr
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/CWoundMorphs.h"
template void std::fill<std::pair<EBodyLocation, CWoundMorphs::CEntry> *, std::pair<EBodyLocation, CWoundMorphs::CEntry> >(std::pair<EBodyLocation, CWoundMorphs::CEntry> *, std::pair<EBodyLocation, CWoundMorphs::CEntry> *, std::pair<EBodyLocation, CWoundMorphs::CEntry> const &);
