// CAIStateGroup_StayNearFoodHall::CAIStateGroup_StayNearFoodHall() -- base CAIStateGroupBase(), own vtable, then the PFoodHall member (+0x20)
// Leaf: ??0CAIStateGroup_StayNearFoodHall@@QAE@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00900129, 36 bytes, thiscall, `ret`.
// Identity: stores own vtable 0x0128BE88 (RTTI .?AVCAIStateGroup_StayNearFoodHall@@, base CAIStateGroupBase : CBaseClass); member vtable 0x01244344 = RTTI .?AV?$CIntelligentPointer@VCThingBuilding@@@@; Ego_r.pdb / FableWin.pdb
//   ??0CAIStateGroup_StayNearFoodHall@@QAE@XZ.
// Callees: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10 (??0CBaseIntelligentPointer@@QAE@XZ, Ego_r.pdb / FableWin.pdb).
// Layout: engine/CAIStateGroupBase.h's retail branch (CAIStateGroupBase : CBaseClass, 0x14); Ego_r.pdb CAIStateGroup_StayNearFoodHall::PFoodHall +0x20; the members before it
//   are left unmodelled. CBaseIntelligentPointer / CIntelligentPointer<T>: the chunk 703 model (0x00900B41).
// History: generated in a chunk batch for a repeated body shape over the CBase_008fd255 / CMemberBase_00a01b10 stand-ins; re-authored on the
//   PDB classes in naming wave 32 (family aisg).
// Class (account C, 2026-12-26): the default constructor is compiler-generated in Ego_r.pdb and FableWin.pdb. The object of
//   CAIStateGroup_StayNearFoodHall::Alloc 0x0090256C writes it, together with the class table, so this row includes that file and has no code of its own.
#include "../src/compiled/00/90/CAIStateGroupStayNearFoodHall_Alloc_0090256c.cpp"
