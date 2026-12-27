// CAIStateGroup_MinionSitAtSchool::GetName() -- static: the AI state group name "SG_MINION_SIT_AT_SCHOOL" as a CCharString
// Leaf: ?GetName@CAIStateGroup_MinionSitAtSchool@@SI?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008FD5A8: push esi; push -1; push "SG_MINION_SIT_AT_SCHOOL"; mov esi, ecx; call
//   CCharString::CCharString(const char*, long) 0x0099EBF0; mov eax, esi; pop esi; ret -- a static __fastcall
//   returning CCharString by value (hidden result in ecx).
// Identity (namepass 2026-10-26): static init call 0x121fc8c registers this GetName with Alloc 0x9021a4 (pushed before it); Alloc 0x9021a4 stores the vtable of CAIStateGroup_MinionSitAtSchool into the new object; literal "SG_MINION_SIT_AT_SCHOOL"; PDB name set ?GetName@CAIStateGroup_MinionSitAtSchool@@SI?AVCCharString@@XZ and ?Alloc@CAIStateGroup_MinionSitAtSchool@@SIPAVCAIStateGroupBase@@XZ.
// Callee: CCharString(const char*, long) 0x0099EBF0 = PDB ??0CCharString@@QAE@PBDJ@Z (was the invented
//   FableCharStringResult_008fd5a8::build).
// Class (account C, 2026-12-26): engine/CAIStateGroup_MinionSitAtSchool.h; before, a local class of this name.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_USESSEAT_VIRTUALS_PASS27
#define FABLE_RETAIL_CAISTATEGROUP_MINIONSITONSEATBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_MINIONSITONSEATBASE_REAL_POWNER
#include "fable_string.h"
#include "engine/CAIStateGroup_MinionSitAtSchool.h"

CCharString FABLE_FASTCALL CAIStateGroup_MinionSitAtSchool::GetName()
{
    return CCharString("SG_MINION_SIT_AT_SCHOOL", -1);
}
