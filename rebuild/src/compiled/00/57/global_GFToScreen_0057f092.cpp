// Leaf: ??0?$pair@PBVCRegion@@VC3DVector@@@std@@QAE@ABU01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0057F092.
// Form: as row 0x00592DFB (the same template function), the types as in row 0x0057F564, shared headers.
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
#include "engine/CRegion.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template std::pair<CRegion const *, C3DVector>::pair(std::pair<CRegion const *, C3DVector> const &);
