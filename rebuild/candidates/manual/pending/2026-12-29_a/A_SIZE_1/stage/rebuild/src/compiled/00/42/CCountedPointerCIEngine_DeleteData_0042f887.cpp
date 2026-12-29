// CCountedPointer::DeleteData(void* data) -- (CCountedPointer<CIEngine>) the counted pointer's per-type deleter: `delete (T*)data`, null-guarded, through the object's virtual destructor (vtable slot 0, flag 1)
// Leaf: ?DeleteData@?$CCountedPointer@VCIEngine@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0042F887, 11 bytes: `test ecx,ecx ; je ; mov eax,[ecx] ; push 1 ; call [eax] ; ret` -- a static __fastcall member (data in ecx);
//   only its address is used: the landed binder 0x0042FD04 stores it as the count block's DeleteFunc (rebuild/oracles/reloc_bindings.tsv binds this spelling).
// Names: Ego_r.pdb (S_GPROC32 in new_frontend_game_component.obj; the public name is an ICF-folded sibling's), FableWin.pdb (new_frontend_game_component.obj), Ego_d.pdb (carved S_GPROC32, new_frontend_game_component.obj): ?DeleteData@?$CCountedPointer@VCIEngine@@@@SIXPAX@Z.
// Shape: engine/CCountedPointer.h DeleteData (`delete static_cast<T*>(data)`); the explicit instantiation emits the COMDAT, as the landed
//   CCountedPointer<CGraphicDataBank>::DeleteData 0x00419036 / CCountedPointer<const CFontBank>::DeleteData 0x0042F864.
// Size mode: 0x0042F887 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CIENGINE
#include "engine/CIEngine.h"

#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<CIEngine>::DeleteData(void*);