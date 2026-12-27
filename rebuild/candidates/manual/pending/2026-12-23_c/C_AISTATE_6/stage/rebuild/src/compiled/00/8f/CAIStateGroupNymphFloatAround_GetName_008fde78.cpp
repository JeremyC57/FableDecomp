// CAIStateGroup_NymphFloatAround::GetName() -- static: the AI state group name "SG_NYMPH_FLOAT_AROUND" as a CCharString
// Leaf: ?GetName@CAIStateGroup_NymphFloatAround@@SI?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008FDE78: push esi; push -1; push "SG_NYMPH_FLOAT_AROUND"; mov esi, ecx; call
//   CCharString::CCharString(const char*, long) 0x0099EBF0; mov eax, esi; pop esi; ret -- a static __fastcall
//   returning CCharString by value (hidden result in ecx).
// Identity (namepass 2026-10-26): static init call 0x122086c registers this GetName with Alloc 0x902686 (pushed before it); Alloc 0x902686 -> ctor 0x90059c stores (last) the vtable of CAIStateGroup_NymphFloatAround at this+0; literal "SG_NYMPH_FLOAT_AROUND"; PDB name set ?GetName@CAIStateGroup_NymphFloatAround@@SI?AVCCharString@@XZ and ?Alloc@CAIStateGroup_NymphFloatAround@@SIPAVCAIStateGroupBase@@XZ.
// Callee: CCharString(const char*, long) 0x0099EBF0 = PDB ??0CCharString@@QAE@PBDJ@Z (was the invented
//   FableCharStringResult_008fde78::build).
// Class (account C, 2026-12-26): engine/CAIStateGroup_NymphFloatAround.h; before, a local class of this name.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "fable_string.h"
#include "engine/CAIStateGroup_NymphFloatAround.h"

CCharString FABLE_FASTCALL CAIStateGroup_NymphFloatAround::GetName()
{
    return CCharString("SG_NYMPH_FLOAT_AROUND", -1);
}
