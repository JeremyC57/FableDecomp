// CAIStateGroup_MinionReactToCriminal::CAIStateGroup_MinionReactToCriminal() -- the CAIStateGroupBase constructor, the vtable, then the two intelligent-pointer members' default constructors
// Leaf: ??0CAIStateGroup_MinionReactToCriminal@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008fec9c, 52 bytes, thiscall, `ret`.
// Identity (proven): it stores vtable 0x0128B1F4 (RTTI .?AVCAIStateGroup_MinionReactToCriminal@@) after the CAIStateGroupBase constructor 0x008FD255; Ego_r.pdb ??0CAIStateGroup_MinionReactToCriminal@@QAE@XZ and members PHero (CIntelligentPointer<CThingPlayerCreature>, +0x14) and PHome (CIntelligentPointer<CThingBuilding>, +0x1C); its scalar deleting destructor's neighbour 0x00901EAD jumps here (the state-group factory).
// Callees: CAIStateGroupBase::CAIStateGroupBase() 0x008FD255, CBaseIntelligentPointer::CBaseIntelligentPointer() 0x00A01B10.
// Class (account C, 2026-12-26): the default constructor is compiler-generated in Ego_r.pdb and FableWin.pdb. The object of CAIStateGroup_MinionReactToCriminal::Alloc 0x00901F6B writes it, together with
//   the class table, so this row includes that file and has no code of its own.
#include "../src/compiled/00/90/CAIStateGroupMinionReactToCriminal_Alloc_00901f6b.cpp"
