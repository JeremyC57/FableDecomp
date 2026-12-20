// CCountedPointer<CBankFileAsyncData>::DeleteData(void* data) -- the counted pointer's per-type deleter: `delete (T*)data`, null-guarded, through the object's virtual destructor (vtable slot 0, flag 1)
// Leaf: ?DeleteData@?$CCountedPointer@VCBankFileAsyncData@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009A42B0, 11 bytes: `test ecx,ecx; je; mov eax,[ecx]; push 1; call [eax]; ret` -- a static __fastcall member (data in
//   ecx); only its address is used (stored as a count block's DeleteFunc).
// Names (CX1, link-first group 1): FableWin.pdb ?DeleteData@?$CCountedPointer@VCBankFileAsyncData@@@@SIXPAX@Z (one PDB); stored by CBankFileAsyncEntry::BeginReadDataAutoAlloc 0x009D6100, which returns a CCountedPointer<CBankFileAsyncData>.
// Shape: engine/CCountedPointer.h DeleteData (`delete static_cast<T*>(data)`) on a polymorphic T; the explicit instantiation emits the COMDAT.
//   T is the shared engine/CBankFileAsyncData.h model (virtual destructor in slot 0).
#include "engine/CBankFileAsyncData.h"
#include "engine/CCountedPointer.h"

template void FABLE_FASTCALL CCountedPointer<CBankFileAsyncData>::DeleteData(void*);
