// CCountedPointer<CVillageTaskPickCrops>::CCountedPointer(const CCountedPointer<CVillageTaskPickCrops>&) -- share the count block of the other pointer
// Leaf: ??0?$CCountedPointer@VCVillageTaskPickCrops@@@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065D822, 28 bytes.
// Caller: the list node maker 0x0065F3BC of std::list<CCountedPointer<CVillageTaskPickCrops> >. The element type is the one of CTCVillage's task list (Ego_r.pdb, FableWin.pdb).
// Layout: Data +0, Info +4; the count is the first word of the block.
#define FABLE_RETAIL_CCOUNTEDPOINTER
#include "engine/CCountedPointer.h"
class CVillageTaskPickCrops;
template CCountedPointer<CVillageTaskPickCrops>::CCountedPointer(const CCountedPointer<CVillageTaskPickCrops>&);
