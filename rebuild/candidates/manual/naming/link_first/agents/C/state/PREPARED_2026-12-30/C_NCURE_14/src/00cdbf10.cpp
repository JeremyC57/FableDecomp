// std::vector::push_back(...) -- Append a record, growing storage if necessary.
// Leaf: ?push_back@?$vector@VCElement@CDataMarkerOutput@@V?$allocator@VCElement@CDataMarkerOutput@@@std@@@std@@QAEXABVCElement@CDataMarkerOutput@@@Z
// Identity: Own parser00cd5170 and GetStringFromDataMarker00cd4ff0 prove CDataMarkerOutput::CElement, PDB original VariableName/DataAsString/DataAsULONG and class V. Replaces old descriptive CMarkerDataEntry with original name. Helpers00cd4e60/00cd4ea0/_M_clear00cdbcc0.
// Layout: original element12 with two CCharString pointers then one word; outer class used only as nested type scope; real STLport vector12.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "engine/CDataMarkerOutput.h"

template void std::vector<CDataMarkerOutput::CElement>::push_back(const CDataMarkerOutput::CElement&);
