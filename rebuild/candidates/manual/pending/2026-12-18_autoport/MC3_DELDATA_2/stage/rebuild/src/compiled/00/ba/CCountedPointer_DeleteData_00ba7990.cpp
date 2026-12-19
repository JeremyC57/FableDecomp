// CCountedPointer<CEngineSimulationBase>::DeleteData(void* data) -- the counted pointer's per-type deleter: `delete (T*)data`, null-guarded
// Leaf: ?DeleteData@?$CCountedPointer@VCEngineSimulationBase@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BA7990, 11 bytes, `test ecx,ecx ; je ; mov eax,[ecx] ; push 1 ; call [eax] ; ret` (delete through the virtual destructor, slot 0). A static __fastcall member (data in ecx): only its address is
//   used, stored as the count block's delete function by the landed 0x00BA7CF0 CCountedPointer<CEngineSimulationBase>(T*).
// New manifest row (missing-code inventory, kit MC3_DELDATA_2): no manifest line held the address the caller's stand-in CountedDestroy_00ba7990 binds.
// Names: a FableWin.pdb public (one PDB set: Ego_r.pdb and Ego_d have no line for it); the caller 0x00BA7CF0 is respelt from the stand-in ?CountedDestroy_00ba7990@@YIXPAX@Z to this spelling in the same kit. Compiled as /O2.
// Shape: engine/CCountedPointer.h DeleteData (`delete static_cast<T*>(data)`) over the shared engine/CEngineSimulationBase.h model; the explicit instantiation emits the COMDAT.
#include "engine/CEngineSimulationBase.h"
#include "engine/CCountedPointer.h"
template void FABLE_FASTCALL CCountedPointer<CEngineSimulationBase>::DeleteData(void*);
