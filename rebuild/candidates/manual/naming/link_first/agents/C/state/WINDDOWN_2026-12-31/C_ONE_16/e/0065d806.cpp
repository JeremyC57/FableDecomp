// CCountedPointer<CVillageTaskPatrol>::CCountedPointer(const CCountedPointer<CVillageTaskPatrol>&) -- share the count block of the other pointer
// Leaf: ??0?$CCountedPointer@VCVillageTaskPatrol@@@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065D806, 56 bytes.
// Caller: the list node maker 0x0065F39B of std::list<CCountedPointer<CVillageTaskPatrol> >. The element type is the one of CTCVillage's task list (Ego_r.pdb, FableWin.pdb).
// Layout: Data +0, Info +4; the count is the first word of the block.
#define FABLE_RETAIL_CCOUNTEDPOINTER
#include "engine/CCountedPointer.h"
class CVillageTaskPatrol;
template CCountedPointer<CVillageTaskPatrol>::CCountedPointer(const CCountedPointer<CVillageTaskPatrol>&);
