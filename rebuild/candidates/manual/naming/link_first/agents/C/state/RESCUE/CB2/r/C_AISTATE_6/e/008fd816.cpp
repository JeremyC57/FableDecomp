// CAIStateGroup_SmallBirdWander::GetName() -- static: the AI state group name "SG_SMALL_BIRD_WANDER" as a CCharString
// Leaf: ?GetName@CAIStateGroup_SmallBirdWander@@SI?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008FD816: push esi; push -1; push "SG_SMALL_BIRD_WANDER"; mov esi, ecx; call
//   CCharString::CCharString(const char*, long) 0x0099EBF0; mov eax, esi; pop esi; ret -- a static __fastcall
//   returning CCharString by value (hidden result in ecx).
// Identity (namepass 2026-10-26): static init call 0x121ff0c registers this GetName with Alloc 0x8ff84e (pushed before it); Alloc 0x8ff84e stores the vtable of CAIStateGroup_SmallBirdWander into the new object; literal "SG_SMALL_BIRD_WANDER"; PDB name set ?GetName@CAIStateGroup_SmallBirdWander@@SI?AVCCharString@@XZ and ?Alloc@CAIStateGroup_SmallBirdWander@@SIPAVCAIStateGroupBase@@XZ.
// Callee: CCharString(const char*, long) 0x0099EBF0 = PDB ??0CCharString@@QAE@PBDJ@Z (was the invented
//   FableCharStringResult_008fd816::build).
// Class (account C, 2026-12-26): engine/CAIStateGroup_SmallBirdWander.h; before, a local class of this name.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#include "fable_string.h"
#include "engine/CAIStateGroup_SmallBirdWander.h"

CCharString FABLE_FASTCALL CAIStateGroup_SmallBirdWander::GetName()
{
    return CCharString("SG_SMALL_BIRD_WANDER", -1);
}
