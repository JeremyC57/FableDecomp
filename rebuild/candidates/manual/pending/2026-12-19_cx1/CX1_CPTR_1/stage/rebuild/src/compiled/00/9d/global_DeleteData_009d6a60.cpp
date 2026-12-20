// CCountedPointer<CBankFileAsyncEntry>::DeleteData(void* data) -- the counted pointer's per-type deleter: `delete (T*)data`, null-guarded, through the object's virtual destructor (vtable slot 0, flag 1)
// Leaf: ?DeleteData@?$CCountedPointer@VCBankFileAsyncEntry@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009D6A60, 11 bytes: `test ecx,ecx; je; mov eax,[ecx]; push 1; call [eax]; ret` -- a static __fastcall member (data in
//   ecx); only its address is used (stored as a count block's DeleteFunc).
// Names (CX1, link-first group 1): FableWin.pdb ?DeleteData@?$CCountedPointer@VCBankFileAsyncEntry@@@@SIXPAX@Z (one PDB); stored inside CBankFileAsyncData::RelocateData 0x009D5670 and the CBankFileAsyncEntry deleting destructor 0x009D6FA0.
// Shape: engine/CCountedPointer.h DeleteData (`delete static_cast<T*>(data)`) on a polymorphic T; the explicit instantiation emits the COMDAT.
//   T is the shared engine/CBankFileAsyncEntry.h model (virtual destructor in slot 0).
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_ENTRYDATASIZE
#define FABLE_RETAIL_CBANKFILEASYNCENTRY_WATER
#include "engine/CBankFileAsyncEntry.h"

template void FABLE_FASTCALL CCountedPointer<CBankFileAsyncEntry>::DeleteData(void*);
