// CCountedPointer::DeleteData(void* data) -- (CCountedPointer<CMeshBankStateBlock>) the counted pointer's per-type deleter: `delete (T*)data`, null-guarded, through the object's virtual destructor (vtable slot 0, flag 1)
// Leaf: ?DeleteData@?$CCountedPointer@VCMeshBankStateBlock@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B3E1A0, 11 bytes: `test ecx,ecx ; je ; mov eax,[ecx] ; push 1 ; call [eax] ; ret` -- a static __fastcall member (data in ecx);
//   only its address is used: the landed binder 0x00B3E580 stores it as the count block's DeleteFunc (rebuild/oracles/reloc_bindings.tsv binds this spelling).
// Names: Ego_r.pdb (S_GPROC32 in engine_resource_manager.obj; the public name is an ICF-folded sibling's), FableWin.pdb (engine_resource_manager.obj), Ego_d.pdb (carved S_GPROC32, engine_resource_manager.obj): ?DeleteData@?$CCountedPointer@VCMeshBankStateBlock@@@@SIXPAX@Z.
// Shape: engine/CCountedPointer.h DeleteData (`delete static_cast<T*>(data)`); the explicit instantiation emits the COMDAT, as the landed
//   CCountedPointer<CGraphicDataBank>::DeleteData 0x00419036 / CCountedPointer<const CFontBank>::DeleteData 0x0042F864.
#define FABLE_RETAIL_CMESHBANKSTATEBLOCK
#include "engine/CMeshBankStateBlock.h"

#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<CMeshBankStateBlock>::DeleteData(void*);