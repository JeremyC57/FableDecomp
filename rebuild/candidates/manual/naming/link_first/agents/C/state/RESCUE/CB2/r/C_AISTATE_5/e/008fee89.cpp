// CAIStateGroup_MinionMotherProtectFamily::CAIStateGroup_MinionMotherProtectFamily() -- base CAIStateGroupBase(), own vtable, then the PEnemy member (+0x14)
// Leaf: ??0CAIStateGroup_MinionMotherProtectFamily@@QAE@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) @ 0x008FEE89, 36 bytes, thiscall, `ret`.
// Identity: stores own vtable 0x0128B2E4 (RTTI .?AVCAIStateGroup_MinionMotherProtectFamily@@, base CAIStateGroupBase : CBaseClass); member vtable 0x0125AAEC = RTTI .?AV?$CIntelligentPointer@$$CBVCThingCreatureBase@@@@; Ego_r.pdb / FableWin.pdb
//   ??0CAIStateGroup_MinionMotherProtectFamily@@QAE@XZ.
// Callees: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10 (??0CBaseIntelligentPointer@@QAE@XZ, Ego_r.pdb / FableWin.pdb).
// Layout: engine/CAIStateGroupBase.h's retail branch (CAIStateGroupBase : CBaseClass, 0x14); Ego_r.pdb CAIStateGroup_MinionMotherProtectFamily::PEnemy +0x14; the members before it
//   are left unmodelled. CBaseIntelligentPointer / CIntelligentPointer<T>: the chunk 703 model (0x00900B41).
// History: generated in a chunk batch for a repeated body shape over the CBase_008fd255 / CMemberBase_00a01b10 stand-ins; re-authored on the
//   PDB classes in naming wave 32 (family aisg).
// Class (account C, 2026-12-26): the default constructor is compiler-generated in Ego_r.pdb and FableWin.pdb. The object of
//   CAIStateGroup_MinionMotherProtectFamily::Alloc 0x00901FD1 writes it, together with the class table, so this row includes that file and has no code of its own.
#include "../src/compiled/00/90/CAIStateGroupMinionMotherProtectFamily_Alloc_00901fd1.cpp"
