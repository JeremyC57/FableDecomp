// public: void __thiscall std::list<CCountedPointer<CVillageTaskTorch>, std::allocator<CCountedPointer<CVillageTaskTorch>>>::push_back(CCountedPointer<CVillageTaskTorch> const &)
// Leaf: ?push_back@?$list@V?$CCountedPointer@VCVillageTaskTorch@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskTorch@@@@@std@@@std@@QAEXABV?$CCountedPointer@VCVillageTaskTorch@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0066051F.
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
class CVillageTaskTorch;
#pragma optimize("s", on)
template void std::list<CCountedPointer<CVillageTaskTorch>, std::allocator<CCountedPointer<CVillageTaskTorch> > >::push_back(CCountedPointer<CVillageTaskTorch> const &);
