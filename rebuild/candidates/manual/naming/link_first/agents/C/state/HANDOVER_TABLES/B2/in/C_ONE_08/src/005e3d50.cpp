// CVectorMap<unsigned long, CAnimationEntry>::Sort() -- sorts the pairs by key and clears the dirty flag
// Leaf: ?Sort@?$CVectorMap@KVCAnimationEntry@@V?$CKeyPairCompareLess@KVCAnimationEntry@@@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005E3D50. Callee: std::sort of the pair range 0x005E3CD0, which fixes the element type.
// Name: FableWin.pdb lists this instance. The older text called it CGuiVarTransferBool::TransferToGui, a propagated label.
// Layout: the {unsigned long, CAnimationEntry} pairs; vector +0x00, Compare +0x0C, Dirty +0x0D.
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_ANIMCOMPONENT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"
#include "engine/CVectorMap.h"

template void CVectorMap<unsigned long, CAnimationEntry>::Sort();
