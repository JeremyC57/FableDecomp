// CCountedPointer<CLUA>::DeleteData(void* data) -- the counted pointer's per-type deleter: `delete (T*)data`, null-guarded
// Leaf: ?DeleteData@?$CCountedPointer@VCLUA@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0041901D, 11 bytes, `test ecx,ecx ; je ; mov eax,[ecx] ; push 1 ; call [eax] ; ret` (delete through the virtual destructor, slot 0). A static __fastcall member (data in ecx): only its address is
//   used, stored as the count block's delete function by the landed 0x00419428 CCountedPointer<CLUA>::Reset.
// New manifest row (missing-code inventory, kit MC1_DELDATA_1): no manifest line held it; the full-link probe found the leaf unresolved.
// Names: the exact spelling the landed binder references (reloc_bindings.tsv binds it to 0x0041901D),
//   a FableWin.pdb public (one PDB set: Ego_r.pdb and Ego_d have no line for it). Compiled as size-mode TU (unaligned start, as the landed ReleaseData 0x004190B6).
// Shape: engine/CCountedPointer.h DeleteData (`delete static_cast<T*>(data)`); the explicit instantiation emits the COMDAT.
#pragma optimize("s",on)
class CLUA {
public:
    virtual ~CLUA();
};
#include "engine/CCountedPointer.h"
template void FABLE_FASTCALL CCountedPointer<CLUA>::DeleteData(void*);
