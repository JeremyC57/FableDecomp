// CAIStateGroup_HoverWanderAroundThing::CAIStateGroup_HoverWanderAroundThing() -- base CAIStateGroup_HoverMovementBase(), own vtable, then the PThing member (+0x1c)
// Leaf: ??0CAIStateGroup_HoverWanderAroundThing@@QAE@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00902907, 36 bytes, thiscall, `ret`.
// Identity: stores own vtable 0x0128D1BC (RTTI .?AVCAIStateGroup_HoverWanderAroundThing@@, base CAIStateGroup_HoverMovementBase : CAIStateGroup_EnemyCreatureBase : CAIStateGroupBase : CBaseClass); member vtable 0x0125C29C = RTTI .?AV?$CIntelligentPointer@$$CBVCThingGameObject@@@@; Ego_r.pdb / FableWin.pdb
//   ??0CAIStateGroup_HoverWanderAroundThing@@QAE@XZ.
// Callees: CAIStateGroup_HoverMovementBase::CAIStateGroup_HoverMovementBase 0x008FF720 (??0CAIStateGroup_HoverMovementBase@@QAE@XZ), CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10 (??0CBaseIntelligentPointer@@QAE@XZ, Ego_r.pdb / FableWin.pdb).
// Layout: engine/CAIStateGroupBase.h's retail branch (CAIStateGroupBase : CBaseClass, 0x14); Ego_r.pdb CAIStateGroup_HoverWanderAroundThing::PThing +0x1c; the members before it
//   are left unmodelled. CBaseIntelligentPointer / CIntelligentPointer<T>: the chunk 703 model (0x00900B41).
// History: generated in a chunk batch for a repeated body shape over the CBase_008ff720 / CMemberBase_00a01b10 stand-ins; re-authored on the
//   PDB classes in naming wave 32 (family aisg).
// NF471 (T3 nf303 0x008FD288, the r469a declaration-only form): retail's ~CAIStateGroup_EnemyCreatureBase is the implicit one, kept once at 0x008FD769
//   (both PDBs flag it compiler-generated; owner 0x008FF744 on engine/CAIStateGroup_EnemyCreatureBase.h). This local model's implicit copy was not retail's (the
//   19-byte ~CAIStateGroupBase shape: the model gives PTargetThing no destructor), so the destructor is declared here and the object
//   references 0x008FD769's ??1CAIStateGroup_EnemyCreatureBase@@UAE@XZ; the row's own bytes are unchanged.
// Class (account C, 2026-12-26): the default constructor is compiler-generated in Ego_r.pdb and FableWin.pdb. The object of
//   CAIStateGroup_HoverWanderAroundThing::Alloc 0x00902E5F writes it, together with the class table, so this row includes that file and has no code of its own.
#include "../src/compiled/00/90/CAIStateGroupHoverWanderAroundThing_Alloc_00902e5f.cpp"
