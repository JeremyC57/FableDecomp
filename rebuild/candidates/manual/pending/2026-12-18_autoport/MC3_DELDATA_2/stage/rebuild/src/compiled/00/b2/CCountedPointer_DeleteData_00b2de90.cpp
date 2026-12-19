// CCountedPointer<CGraphicBankStateBlock>::DeleteData(void* data) -- the counted pointer's per-type deleter: `delete (T*)data`, null-guarded
// Leaf: ?DeleteData@?$CCountedPointer@VCGraphicBankStateBlock@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B2DE90, 11 bytes, `test ecx,ecx ; je ; mov eax,[ecx] ; push 1 ; call [eax] ; ret` (delete through the virtual destructor, slot 0). A static __fastcall member (data in ecx): only its address is
//   used, stored as the count block's delete function by the landed 0x00B2E340 CCountedPointer<CGraphicBankStateBlock>(T*).
// New manifest row (missing-code inventory, kit MC3_DELDATA_2): no manifest line held the address the caller's stand-in Destroy_00b2de90 binds.
// Names: a FableWin.pdb public (one PDB set: Ego_r.pdb and Ego_d have no line for it); the caller 0x00B2E340 is respelt from the stand-in ?Destroy_00b2de90@@YIXPAX@Z to this spelling in the same kit. Compiled as /O2.
// Shape: engine/CCountedPointer.h DeleteData (`delete static_cast<T*>(data)`) over the shared engine/CGraphicBankStateBlock.h model; the explicit instantiation emits the COMDAT.
#define FABLE_RETAIL_CGRAPHICBANKSTATEBLOCK
#include "engine/CGraphicBankStateBlock.h"
#include "engine/CCountedPointer.h"
template void FABLE_FASTCALL CCountedPointer<CGraphicBankStateBlock>::DeleteData(void*);
