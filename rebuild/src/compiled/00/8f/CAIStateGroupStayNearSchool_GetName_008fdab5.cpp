// CAIStateGroup_StayNearSchool::GetName() -- static: the AI state group name "SG_STAY_NEAR_SCHOOL" as a CCharString
// Leaf: ?GetName@CAIStateGroup_StayNearSchool@@SI?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008FDAB5: push esi; push -1; push "SG_STAY_NEAR_SCHOOL"; mov esi, ecx; call
//   CCharString::CCharString(const char*, long) 0x0099EBF0; mov eax, esi; pop esi; ret -- a static __fastcall
//   returning CCharString by value (hidden result in ecx).
// Identity (namepass 2026-10-26): static init call 0x122045c registers this GetName with Alloc 0x8ffe18 (pushed before it); Alloc 0x8ffe18 stores the vtable of CAIStateGroup_StayNearSchool into the new object; literal "SG_STAY_NEAR_SCHOOL"; PDB name set ?GetName@CAIStateGroup_StayNearSchool@@SI?AVCCharString@@XZ and ?Alloc@CAIStateGroup_StayNearSchool@@SIPAVCAIStateGroupBase@@XZ.
// Callee: CCharString(const char*, long) 0x0099EBF0 = PDB ??0CCharString@@QAE@PBDJ@Z (was the invented
//   FableCharStringResult_008fdab5::build).
// Class (account C, 2026-12-26): engine/CAIStateGroup_StayNearSchool.h; before, a local class of this name.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#include "fable_string.h"
#include "engine/CAIStateGroup_StayNearSchool.h"

CCharString FABLE_FASTCALL CAIStateGroup_StayNearSchool::GetName()
{
    return CCharString("SG_STAY_NEAR_SCHOOL", -1);
}
