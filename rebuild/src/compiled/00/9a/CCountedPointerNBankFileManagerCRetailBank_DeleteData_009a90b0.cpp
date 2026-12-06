// CCountedPointer::DeleteData(void* data) -- (CCountedPointer<NBankFileManager::CRetailBank>) the counted pointer's per-type deleter: `delete (T*)data`, null-guarded, through the object's virtual destructor (vtable slot 0, flag 1)
// Leaf: ?DeleteData@?$CCountedPointer@VCRetailBank@NBankFileManager@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009A90B0, 11 bytes: `test ecx,ecx ; je ; mov eax,[ecx] ; push 1 ; call [eax] ; ret` -- a static __fastcall member (data in ecx);
//   only its address is used: the landed binder 0x009A9D10 stores it as the count block's DeleteFunc (rebuild/oracles/reloc_bindings.tsv binds this spelling).
// Names: Ego_r.pdb (S_GPROC32 in lib_bank_file_manager.obj; the public name is an ICF-folded sibling's), FableWin.pdb (lib_bank_file_manager.obj), Ego_d.pdb (carved S_GPROC32, lib_bank_file_manager.obj): ?DeleteData@?$CCountedPointer@VCRetailBank@NBankFileManager@@@@SIXPAX@Z.
// Shape: engine/CCountedPointer.h DeleteData (`delete static_cast<T*>(data)`); the explicit instantiation emits the COMDAT, as the landed
//   CCountedPointer<CGraphicDataBank>::DeleteData 0x00419036 / CCountedPointer<const CFontBank>::DeleteData 0x0042F864.
#define FABLE_RETAIL_CBANKFILEMANAGER
#include "fable_retail_banks.h"

#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<NBankFileManager::CRetailBank>::DeleteData(void*);