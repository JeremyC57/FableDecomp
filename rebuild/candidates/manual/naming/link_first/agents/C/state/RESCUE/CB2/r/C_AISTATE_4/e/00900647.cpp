// CAIStateGroup_JackDragon::CAIStateGroup_JackDragon() -- base CAIStateGroupBase(), this vtable, then the seven intelligent-pointer members
// Leaf: ??0CAIStateGroup_JackDragon@@QAE@XZ
// Pragma: optimize("s", on) -- the size TU caches the vtable shared by the five CThing pointers in edi
// (the 0x009001xx..0x009006xx state-group constructors are one size-optimised module; see 0x00900173).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00900647, length 119 bytes.
// Callees: CAIStateGroupBase::CAIStateGroupBase @ 0x008FD255, CBaseIntelligentPointer::CBaseIntelligentPointer
// @ 0x00A01B10 (x7). Vtables (rtti-vtables.tsv): CAIStateGroup_JackDragon 0x0128C170, CIntelligentPointer<..>
// 0x0123E7D8 (PEnemy, CThingCreatureBase), 0x01238C6C (the five CThing markers, cached in edi),
// 0x0123E7E0 (PInvisibleBodgeCreature, CThingAICreature).
//
// CIntelligentPointer<T>() : CBaseIntelligentPointer() {} (its vtable stored through the member address
// in ebx/edi). PDB layout: PEnemy +0x14, PLandedMarker +0x1c, PHoverMarker1/2 +0x24/+0x2c,
// PStrafeMarker1/2 +0x34/+0x3c, PInvisibleBodgeCreature +0x44, then frames/state and the dragon position
// table (no constructor code). No engine header for CAIStateGroup_JackDragon: local model.
#pragma optimize("s", on)

// Class (account C, 2026-12-26): the default constructor is compiler-generated in Ego_r.pdb and FableWin.pdb. The object of CAIStateGroup_JackDragon::Alloc 0x0090269C writes it, together with
//   the class table, so this row includes that file and has no code of its own.
#include "../src/compiled/00/90/CAIStateGroupJackDragon_Alloc_0090269c.cpp"
