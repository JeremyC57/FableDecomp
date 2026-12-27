// CAIStateGroup_SleepOnFloor::GetName() -- static: the AI state group name "SG_SLEEP_ON_FLOOR" as a CCharString
// Leaf: ?GetName@CAIStateGroup_SleepOnFloor@@SI?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008FE534: push esi; push -1; push "SG_SLEEP_ON_FLOOR"; mov esi, ecx; call
//   CCharString::CCharString(const char*, long) 0x0099EBF0; mov eax, esi; pop esi; ret -- a static __fastcall
//   returning CCharString by value (hidden result in ecx).
// Identity (namepass 2026-10-26): static init call 0x1221334 registers this GetName with Alloc 0x902c13 (pushed before it); Alloc 0x902c13 -> ctor 0x90181d stores (last) the vtable of CAIStateGroup_SleepOnFloor at this+0; literal "SG_SLEEP_ON_FLOOR"; PDB name set ?GetName@CAIStateGroup_SleepOnFloor@@SI?AVCCharString@@XZ and ?Alloc@CAIStateGroup_SleepOnFloor@@SIPAVCAIStateGroupBase@@XZ.
// Callee: CCharString(const char*, long) 0x0099EBF0 = PDB ??0CCharString@@QAE@PBDJ@Z (was the invented
//   FableCharStringResult_008fe534::build).
// Class (account C, 2026-12-26): engine/CAIStateGroup_SleepOnFloor.h; before, a local class of this name.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "fable_string.h"
#include "engine/CAIStateGroup_SleepOnFloor.h"

CCharString FABLE_FASTCALL CAIStateGroup_SleepOnFloor::GetName()
{
    return CCharString("SG_SLEEP_ON_FLOOR", -1);
}
