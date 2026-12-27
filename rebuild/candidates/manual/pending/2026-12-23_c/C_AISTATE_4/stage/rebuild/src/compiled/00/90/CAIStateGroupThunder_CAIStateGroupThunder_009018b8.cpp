// CAIStateGroup_Thunder::CAIStateGroup_Thunder() -- the CAIStateGroupBase constructor, the vtable, then the two intelligent-pointer members' default constructors
// Leaf: ??0CAIStateGroup_Thunder@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009018b8, 52 bytes, thiscall, `ret`.
// Identity (proven): it stores vtable 0x0128CE2C (RTTI .?AVCAIStateGroup_Thunder@@) after the CAIStateGroupBase constructor 0x008FD255; Ego_r.pdb ??0CAIStateGroup_Thunder@@QAE@XZ and members PArenaCentre (CIntelligentPointer<CThing>, +0x14) and PTargetThing (CIntelligentPointer<CThingCreatureBase>, +0x1D after the bool bIsRangeAttack: the class is byte-packed in the PDB too); reached by a tail jump from 0x00902C4D.
// Callees: CAIStateGroupBase::CAIStateGroupBase() 0x008FD255, CBaseIntelligentPointer::CBaseIntelligentPointer() 0x00A01B10.
// Class (account C, 2026-12-26): the default constructor is compiler-generated in Ego_r.pdb and FableWin.pdb. The object of CAIStateGroup_Thunder::Alloc 0x00902C3F writes it, together with
//   the class table, so this row includes that file and has no code of its own.
#include "../src/compiled/00/90/CAIStateGroupThunder_Alloc_00902c3f.cpp"
