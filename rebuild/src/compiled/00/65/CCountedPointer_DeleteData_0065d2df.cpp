// CCountedPointer<CVillageTaskCarryCrate>::DeleteData(void* data) -- the counted pointer's per-type deleter: `delete (T*)data`, null-guarded
// Leaf: ?DeleteData@?$CCountedPointer@VCVillageTaskCarryCrate@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065D2DF, 11 bytes, `test ecx,ecx ; je ; mov eax,[ecx] ; push 1 ; call [eax] ; ret` (delete through the
//   virtual destructor, slot 0). A static __fastcall member (data in ecx): only its address is used, stored as the count block's delete
//   function by the landed 0x0065E33B CCountedPointer<CVillageTaskCarryCrate>(T*).
// New manifest row (kit LF2_CRATE_1; draft from the missing-code inventory): held while 0x00659C7E emitted a differing copy from a non-polymorphic
//   local model. Names: the spelling the landed binder references (reloc_bindings.tsv binds it to 0x0065D2DF), a FableWin.pdb public (one
//   PDB set). Shape: engine/CCountedPointer.h DeleteData (`delete static_cast<T*>(data)`); the explicit instantiation emits the COMDAT.
#pragma optimize("s",on)
#define FABLE_RETAIL_CVILLAGETASKCARRYCRATE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#include "engine/CThing.h"
#include "engine/CVillageTaskCarryCrate.h"
#include "engine/CCountedPointer.h"
template void FABLE_FASTCALL CCountedPointer<CVillageTaskCarryCrate>::DeleteData(void*);
