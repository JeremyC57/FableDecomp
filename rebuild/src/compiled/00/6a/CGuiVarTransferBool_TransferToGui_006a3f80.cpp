// CVectorMap<long, CIntelligentPointer<CThing> >::Sort() -- sorts the pairs by key and clears the dirty flag
// Leaf: ?Sort@?$CVectorMap@JV?$CIntelligentPointer@VCThing@@@@V?$CKeyPairCompareLess@JV?$CIntelligentPointer@VCThing@@@@@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006A3F80. Callee: std::sort of the pair range 0x006A3F20, which fixes the element type.
// Name: FableWin.pdb lists this instance. The older text called it CGuiVarTransferBool::TransferToGui, a propagated label.
// Layout: the {long, CIntelligentPointer<CThing>} pairs; vector +0x00, Compare +0x0C, Dirty +0x0D.
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CVectorMap.h"

class CThing;
template void CVectorMap<long, CIntelligentPointer<CThing> >::Sort();
