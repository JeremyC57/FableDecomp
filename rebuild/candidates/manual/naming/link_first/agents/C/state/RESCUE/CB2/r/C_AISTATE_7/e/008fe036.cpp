// CAIStateGroup_MinionReactToBurglary::GetName() -- static: the AI state group name "SG_MINION_REACT_TO_BURGLARY" as a CCharString
// Leaf: ?GetName@CAIStateGroup_MinionReactToBurglary@@SI?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008FE036: push esi; push -1; push "SG_MINION_REACT_TO_BURGLARY"; mov esi, ecx; call
//   CCharString::CCharString(const char*, long) 0x0099EBF0; mov eax, esi; pop esi; ret -- a static __fastcall
//   returning CCharString by value (hidden result in ecx).
// Identity (namepass 2026-10-26): static init call 0x1220f9c registers this GetName with Alloc 0x9028a1 (pushed before it); Alloc 0x9028a1 -> ctor 0x900a6d stores (last) the vtable of CAIStateGroup_MinionReactToBurglary at this+0; literal "SG_MINION_REACT_TO_BURGLARY"; PDB name set ?GetName@CAIStateGroup_MinionReactToBurglary@@SI?AVCCharString@@XZ and ?Alloc@CAIStateGroup_MinionReactToBurglary@@SIPAVCAIStateGroupBase@@XZ.
// Callee: CCharString(const char*, long) 0x0099EBF0 = PDB ??0CCharString@@QAE@PBDJ@Z (was the invented
//   FableCharStringResult_008fe036::build).
// Class (account C, 2026-12-26): engine/CAIStateGroup_MinionReactToBurglary.h; before, a local class of this name.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "fable_string.h"
#include "engine/CAIStateGroup_MinionReactToBurglary.h"

CCharString FABLE_FASTCALL CAIStateGroup_MinionReactToBurglary::GetName()
{
    return CCharString("SG_MINION_REACT_TO_BURGLARY", -1);
}
