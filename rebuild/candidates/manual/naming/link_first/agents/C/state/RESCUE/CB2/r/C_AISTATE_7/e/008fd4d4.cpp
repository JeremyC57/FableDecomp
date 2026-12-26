// CAIStateGroup_MinionReactToUnconsciousPerson::GetName() -- static: the AI state group name "SG_MINION_REACT_TO_UNCONSCIOUS_PERSON" as a CCharString
// Leaf: ?GetName@CAIStateGroup_MinionReactToUnconsciousPerson@@SI?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008FD4D4: push esi; push -1; push "SG_MINION_REACT_TO_UNCONSCIOUS_PERSON"; mov esi, ecx; call
//   CCharString::CCharString(const char*, long) 0x0099EBF0; mov eax, esi; pop esi; ret -- a static __fastcall
//   returning CCharString by value (hidden result in ecx).
// Identity (namepass 2026-10-26): static init call 0x121fb9c registers this GetName with Alloc 0x9020f6 (pushed before it); Alloc 0x9020f6 -> ctor 0x8ff0e4 stores (last) the vtable of CAIStateGroup_MinionReactToUnconsciousPerson at this+0; literal "SG_MINION_REACT_TO_UNCONSCIOUS_PERSON"; PDB name set ?GetName@CAIStateGroup_MinionReactToUnconsciousPerson@@SI?AVCCharString@@XZ and ?Alloc@CAIStateGroup_MinionReactToUnconsciousPerson@@SIPAVCAIStateGroupBase@@XZ.
// Callee: CCharString(const char*, long) 0x0099EBF0 = PDB ??0CCharString@@QAE@PBDJ@Z (was the invented
//   FableCharStringResult_008fd4d4::build).
// Class (account C, 2026-12-26): engine/CAIStateGroup_MinionReactToUnconsciousPerson.h; before, a local class of this name.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "fable_string.h"
#include "engine/CAIStateGroup_MinionReactToUnconsciousPerson.h"

CCharString FABLE_FASTCALL CAIStateGroup_MinionReactToUnconsciousPerson::GetName()
{
    return CCharString("SG_MINION_REACT_TO_UNCONSCIOUS_PERSON", -1);
}
