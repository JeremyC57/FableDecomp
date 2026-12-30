// std::vector::_M_insert_overflow(...) -- Grow storage and insert string-bearing records.
// Leaf: ?_M_insert_overflow@?$vector@VCElement@CDataMarkerOutput@@V?$allocator@VCElement@CDataMarkerOutput@@@std@@@std@@IAEXPAVCElement@CDataMarkerOutput@@ABV34@ABU__false_type@2@I_N@Z
// Identity: Own parser00cd5170 and GetStringFromDataMarker00cd4ff0 prove CDataMarkerOutput::CElement, PDB original VariableName/DataAsString/DataAsULONG and class V. Replaces old descriptive CMarkerDataEntry with original name. Helpers00cd4e60/00cd4ea0/_M_clear00cdbcc0.
// Layout: original element12 with two CCharString pointers then one word; outer class used only as nested type scope; real STLport vector12.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#include "engine/CDataMarkerOutput.h"

template void std::vector<CDataMarkerOutput::CElement>::_M_insert_overflow(CDataMarkerOutput::CElement*, const CDataMarkerOutput::CElement&, const std::__false_type&, unsigned int, bool);
