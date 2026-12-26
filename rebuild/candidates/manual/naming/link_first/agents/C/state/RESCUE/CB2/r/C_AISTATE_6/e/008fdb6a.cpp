// CAIStateGroup_CleanWork::GetName() -- static: the AI state group name "SG_CLEAN_WORK" as a CCharString
// Leaf: ?GetName@CAIStateGroup_CleanWork@@SI?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008FDB6A: push esi; push -1; push "SG_CLEAN_WORK"; mov esi, ecx; call
//   CCharString::CCharString(const char*, long) 0x0099EBF0; mov eax, esi; pop esi; ret -- a static __fastcall
//   returning CCharString by value (hidden result in ecx).
// Identity (namepass 2026-10-26): static init call 0x12204ac registers this GetName with Alloc 0x8fff34 (pushed before it); Alloc 0x8fff34 stores the vtable of CAIStateGroup_CleanWork into the new object; literal "SG_CLEAN_WORK"; PDB name set ?GetName@CAIStateGroup_CleanWork@@SI?AVCCharString@@XZ and ?Alloc@CAIStateGroup_CleanWork@@SIPAVCAIStateGroupBase@@XZ.
// Callee: CCharString(const char*, long) 0x0099EBF0 = PDB ??0CCharString@@QAE@PBDJ@Z (was the invented
//   FableCharStringResult_008fdb6a::build).
// Class (account C, 2026-12-26): engine/CAIStateGroup_CleanWork.h; before, a local class of this name.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#include "fable_string.h"
#include "engine/CAIStateGroup_CleanWork.h"

CCharString FABLE_FASTCALL CAIStateGroup_CleanWork::GetName()
{
    return CCharString("SG_CLEAN_WORK", -1);
}
