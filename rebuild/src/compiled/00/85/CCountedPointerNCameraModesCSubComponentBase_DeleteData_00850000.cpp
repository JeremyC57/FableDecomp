// CCountedPointer::DeleteData(void* data) -- (CCountedPointer<NCameraModes::CSubComponentBase>) the counted pointer's per-type deleter: `delete (T*)data`, null-guarded, through the object's virtual destructor (vtable slot 3, flag 1)
// Leaf: ?DeleteData@?$CCountedPointer@VCSubComponentBase@NCameraModes@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00850000, 12 bytes: `test ecx,ecx ; je ; mov eax,[ecx] ; push 1 ; call [eax+Ch] ; ret` -- a static __fastcall member (data in ecx);
//   only its address is used: the landed binder 0x00873250 stores it as the count block's DeleteFunc (rebuild/oracles/reloc_bindings.tsv binds this spelling).
// Names: Ego_r.pdb (S_GPROC32 in cm_move_on_cylinder.obj; also its public name), FableWin.pdb (cm_move_on_cylinder.obj), Ego_d.pdb (carved S_GPROC32, cm_move_on_cylinder.obj): ?DeleteData@?$CCountedPointer@VCSubComponentBase@NCameraModes@@@@SIXPAX@Z.
// The destructor is vtable slot 3 (`call [eax+0Ch]`): engine/NCameraModes_CPhysicsLeaf.h's FABLE_RETAIL_NCAMERAMODES_CPHYSICSLEAF_CYLINDER branch
//   declares FrameUpdate / Reset / GetType before ~CSubComponentBase (the default branch puts it at slot 0).
// Shape: engine/CCountedPointer.h DeleteData (`delete static_cast<T*>(data)`); the explicit instantiation emits the COMDAT, as the landed
//   CCountedPointer<CGraphicDataBank>::DeleteData 0x00419036 / CCountedPointer<const CFontBank>::DeleteData 0x0042F864.
#define FABLE_RETAIL_NCAMERAMODES_CPHYSICSLEAF_CYLINDER
#include "engine/NCameraModes_CPhysicsLeaf.h"

#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<NCameraModes::CSubComponentBase>::DeleteData(void*);