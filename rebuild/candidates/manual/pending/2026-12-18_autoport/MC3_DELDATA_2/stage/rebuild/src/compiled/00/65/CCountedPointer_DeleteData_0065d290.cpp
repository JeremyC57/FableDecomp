// CCountedPointer<CVillageTaskTorch>::DeleteData(void* data) -- the counted pointer's per-type deleter: `delete (T*)data`, null-guarded
// Leaf: ?DeleteData@?$CCountedPointer@VCVillageTaskTorch@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065D290, 11 bytes, `test ecx,ecx ; je ; mov eax,[ecx] ; push 1 ; call [eax] ; ret` (delete through the virtual destructor, slot 0). A static __fastcall member (data in ecx): only its address is
//   used, stored as the count block's delete function by the landed 0x0065E25A CCountedPointer<CVillageTaskTorch>(T*).
// New manifest row (missing-code inventory, kit MC3_DELDATA_2): no manifest line held the address the caller's stand-in Destroy_0065d290 binds.
// Names: a FableWin.pdb public (one PDB set: Ego_r.pdb and Ego_d have no line for it); the caller 0x0065E25A is respelt from the stand-in ?Destroy_0065d290@@YIXPAX@Z to this spelling in the same kit. Compiled as /O2.
// Shape: engine/CCountedPointer.h DeleteData (`delete static_cast<T*>(data)`) over the shared engine/CVillageTaskTorch.h model; the explicit instantiation emits the COMDAT.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CVILLAGETASKTORCH
#include "engine/CVillageTaskTorch.h"
#include "engine/CCountedPointer.h"
template void FABLE_FASTCALL CCountedPointer<CVillageTaskTorch>::DeleteData(void*);
