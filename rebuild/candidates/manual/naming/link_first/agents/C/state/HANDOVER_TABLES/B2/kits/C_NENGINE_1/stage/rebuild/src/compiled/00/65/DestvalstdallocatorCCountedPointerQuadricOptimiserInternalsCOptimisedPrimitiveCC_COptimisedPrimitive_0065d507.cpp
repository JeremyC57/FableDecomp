// CCountedPointer<CVillageTaskPatrol>::ReleaseData() -- drop one reference: at zero the block's DeleteFunc runs on its Data and the block is freed; then Data and Info are cleared
// Leaf: ?ReleaseData@?$CCountedPointer@VCVillageTaskPatrol@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065D507, 44 bytes; size TU.
// Name: Ego_r.pdb, Ego_d.pdb and FableWin.pdb. The destructor is `{ ReleaseData(); }`: 5 bytes, a `jmp` here, at 0x0065E1D6 and 0x0065F92F.
// Callees: the count block's DeleteFunc (indirect, __fastcall), operator delete 0x00BFE9BC.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "engine/CCountedPointer.h"
class CVillageTaskPatrol;
#pragma optimize("s", on)
template void CCountedPointer<CVillageTaskPatrol>::ReleaseData();
