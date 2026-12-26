// CAIStateGroup_MinionReactToCrime::CAIStateGroup_MinionReactToCrime() -- construct the state group: base CAIStateGroupBase, own vtable, the ForceOpenBuilding tracked pointer
// Leaf: ??0CAIStateGroup_MinionReactToCrime@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00900B41, 36 bytes, thiscall, `ret`; a size-optimised TU packed without padding (the
//   previous function, the MinionReactToNoise ??_G, ends with `ret 4` at 0x00900B3E), so the unaligned start is a real one.
// Identity (proven): stores the CAIStateGroup_MinionReactToCrime vtable 0x0128C558 (RTTI .?AVCAIStateGroup_MinionReactToCrime@@;
//   slot 0 is its ??_G 0x00900B65 right after this body); the member vtable 0x01244344 is .?AV?$CIntelligentPointer@VCThingBuilding@@@@,
//   at +0x1B = Ego_r.pdb CAIStateGroup_MinionReactToCrime::ForceOpenBuilding (offset 27, CIntelligentPointer<CThingBuilding>);
//   Ego_r.pdb name set ??0CAIStateGroup_MinionReactToCrime@@QAE@XZ. Callers: the derived ctor
//   CAIStateGroup_MinionReactToCrimeFromSleep 0x00900B81 and the two Alloc-style factories 0x009028DB / 0x009028F4.
//   The catalog label "CAIStateGroupBehaviourBase::CAIStateGroupBehaviourBase" is wrong (NAME_FIXES).
// Callees: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10.
// Class (account C, 2026-12-26): the default constructor is compiler-generated in Ego_r.pdb and FableWin.pdb. The object of CAIStateGroup_MinionReactToCrime::Alloc 0x009028CD writes it, together with
//   the class table, so this row includes that file and has no code of its own.
#include "../src/compiled/00/90/CAIStateGroupMinionReactToCrime_Alloc_009028cd.cpp"
