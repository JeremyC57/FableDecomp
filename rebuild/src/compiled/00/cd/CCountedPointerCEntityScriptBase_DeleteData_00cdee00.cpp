// CCountedPointer::DeleteData(void* data) -- (CCountedPointer<CEntityScriptBase>) the counted pointer's per-type deleter: `delete (T*)data`, null-guarded, through the object's virtual destructor (vtable slot 0, flag 1)
// Leaf: ?DeleteData@?$CCountedPointer@VCEntityScriptBase@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CDEE00, 11 bytes: `test ecx,ecx ; je ; mov eax,[ecx] ; push 1 ; call [eax] ; ret` -- a static __fastcall member (data in ecx);
//   only its address is used: the landed binder 0x00EB1F80 stores it as the count block's DeleteFunc (rebuild/oracles/reloc_bindings.tsv binds this spelling).
// Names: Ego_r.pdb (S_GPROC32 in register_scripts.obj; the public name is an ICF-folded sibling's), FableWin.pdb (register_scripts.obj); not among the carved Ego_d.pdb records: ?DeleteData@?$CCountedPointer@VCEntityScriptBase@@@@SIXPAX@Z.
// Shape: engine/CCountedPointer.h DeleteData (`delete static_cast<T*>(data)`); the explicit instantiation emits the COMDAT, as the landed
//   CCountedPointer<CGraphicDataBank>::DeleteData 0x00419036 / CCountedPointer<const CFontBank>::DeleteData 0x0042F864.
#define FABLE_RETAIL_NSCRIPT
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CEntityScriptBase.h"

#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<CEntityScriptBase>::DeleteData(void*);