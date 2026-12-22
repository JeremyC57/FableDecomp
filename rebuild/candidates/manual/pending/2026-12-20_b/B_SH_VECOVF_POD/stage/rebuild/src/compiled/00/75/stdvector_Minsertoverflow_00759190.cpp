// std::vector<std::pair<EBodyLocation, CWoundMorphs::CEntry> >::_M_insert_overflow -- STLport 4.6: grow the wound morph map's storage around position
// Leaf: ?_M_insert_overflow@?$vector@U?$pair@W4EBodyLocation@@VCEntry@CWoundMorphs@@@std@@V?$allocator@U?$pair@W4EBodyLocation@@VCEntry@CWoundMorphs@@@std@@@2@@std@@IAEXPAU?$pair@W4EBodyLocation@@VCEntry@CWoundMorphs@@@2@ABU32@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00759190. Callees: __uninitialized_copy 0x007586E0, __uninitialized_fill_n 0x00758720.
// Element: 44 bytes, the key and the 40-byte CWoundMorphs::CEntry; trivially destructible, so only the old storage is freed.
// B_SH_VECOVF_POD (2026-12-22): the body is the shared stlport/fable_containers.h one, instantiated on the real element type; the row-local model is gone. Bytes unchanged.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "stlport/fable_containers.h"
#include "engine/CWoundMorphs.h"
template void std::vector<std::pair<EBodyLocation, CWoundMorphs::CEntry> >::_M_insert_overflow(std::pair<EBodyLocation, CWoundMorphs::CEntry>*, const std::pair<EBodyLocation, CWoundMorphs::CEntry>&, const std::__false_type&, unsigned int, bool);
