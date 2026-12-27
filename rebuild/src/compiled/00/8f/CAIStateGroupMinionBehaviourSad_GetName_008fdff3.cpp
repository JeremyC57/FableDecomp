// CAIStateGroup_MinionBehaviourSad::GetName() -- static: the AI state group name "SG_MINION_BEHAVIOUR_SAD" as a CCharString
// Leaf: ?GetName@CAIStateGroup_MinionBehaviourSad@@SI?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008FDFF3: push esi; push -1; push "SG_MINION_BEHAVIOUR_SAD"; mov esi, ecx; call
//   CCharString::CCharString(const char*, long) 0x0099EBF0; mov eax, esi; pop esi; ret -- a static __fastcall
//   returning CCharString by value (hidden result in ecx).
// Identity (namepass 2026-10-26): static init call 0x1220f24 registers this GetName with Alloc 0x902e25 (pushed before it); Alloc 0x902e25 -> ctor 0x902825 stores (last) the vtable of CAIStateGroup_MinionBehaviourSad at this+0; literal "SG_MINION_BEHAVIOUR_SAD"; PDB name set ?GetName@CAIStateGroup_MinionBehaviourSad@@SI?AVCCharString@@XZ and ?Alloc@CAIStateGroup_MinionBehaviourSad@@SIPAVCAIStateGroupBase@@XZ.
// Callee: CCharString(const char*, long) 0x0099EBF0 = PDB ??0CCharString@@QAE@PBDJ@Z (was the invented
//   FableCharStringResult_008fdff3::build).
// Class (account C, 2026-12-26): engine/CAIStateGroup_MinionBehaviourSad.h; before, a local class of this name.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBEHAVIOURBASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPERCEIVETHING
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARENESS
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CAIStateGroup_MinionBehaviourSad.h"

CCharString FABLE_FASTCALL CAIStateGroup_MinionBehaviourSad::GetName()
{
    return CCharString("SG_MINION_BEHAVIOUR_SAD", -1);
}
