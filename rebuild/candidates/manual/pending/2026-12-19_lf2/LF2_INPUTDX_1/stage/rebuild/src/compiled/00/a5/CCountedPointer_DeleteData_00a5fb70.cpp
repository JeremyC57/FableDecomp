// CCountedPointer<CJoystick>::DeleteData(void* data) -- the counted pointer's per-type deleter: `delete (T*)data`, null-guarded
// Leaf: ?DeleteData@?$CCountedPointer@VCJoystick@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A5FB70, 12 bytes, `test ecx,ecx ; je ; mov eax,[ecx] ; push 1 ; call [eax+24h] ; ret` (delete through the virtual destructor, slot 9). A static __fastcall member (data in ecx): only its address is
//   used, stored as the count block's delete function by the landed 0x00A5FC30 CCountedPointer<CJoystick>(T*).
// New manifest row (missing-code inventory, kit MC3_DELDATA_2): no manifest line held the address the caller's stand-in CountedDestroy_00a5fb70 binds.
// Names: Ego_r.pdb and FableWin.pdb publics; the caller 0x00A5FC30 is respelt from the stand-in ?CountedDestroy_00a5fb70@@YIXPAX@Z to this spelling in the same kit. Compiled as /O2.
// Shape: engine/CCountedPointer.h DeleteData (`delete static_cast<T*>(data)`) over the shared engine/CJoystick.h model; the explicit instantiation emits the COMDAT.
#define FABLE_RETAIL_CJOYSTICK
#define FABLE_RETAIL_CJOYSTICK_VIRTUALS
#include "engine/CJoystick.h"
#include "engine/CCountedPointer.h"
template void FABLE_FASTCALL CCountedPointer<CJoystick>::DeleteData(void*);
