// CAIStateGroup_MinionSitOutside::CAIStateGroup_MinionSitOutside() -- base CAIStateGroup_MinionSitOnSeatBase(), then this class's own vtable
// Leaf: ??0CAIStateGroup_MinionSitOutside@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009021C8, 18 bytes, thiscall, `ret`.
// Identity: stores own vtable 0x0128D00C (RTTI .?AVCAIStateGroup_MinionSitOutside@@, base chain CAIStateGroup_MinionSitOnSeat : CAIStateGroup_MinionSitOnSeatBase : CAIStateGroup_UsesSeat : CAIStateGroupBase : CBaseClass); FableWin.pdb ??0CAIStateGroup_MinionSitOutside@@QAE@XZ.
// Callees: CAIStateGroup_MinionSitOnSeatBase::CAIStateGroup_MinionSitOnSeatBase 0x008FF247 (??0CAIStateGroup_MinionSitOnSeatBase@@QAE@XZ, Ego_r.pdb / FableWin.pdb; the callee stores the CAIStateGroup_MinionSitOnSeatBase vtable).
// Layout: engine/CAIStateGroupBase.h's retail branch (CAIStateGroupBase : CBaseClass); no member is touched, so none is modelled.
// Shape: a polymorphic class with no members of its own to initialise; the ctor of CAIStateGroup_MinionSitOnSeat is inlined (FableWin.pdb-only symbol), so the call goes to CAIStateGroup_MinionSitOnSeatBase.
// History: generated in a chunk batch ("One of 265 bodies of this shape") over the invented base ??0CAIStateGroupBehaviourBase@N_008ff247@@QAE@XZ;
//   re-authored on the RTTI / PDB classes in naming wave 32 (family aisd).
// NF471 (T3 nf303 0x008FD288, the r469a declaration-only form): retail's ~CAIStateGroup_UsesSeat is the implicit one, kept once at 0x008FD544
//   (both PDBs flag it compiler-generated; owner 0x008FF22B on engine/CAIStateGroup_UsesSeat.h). This local model's implicit copy was not retail's (the
//   19-byte ~CAIStateGroupBase shape: the model gives PSeat no destructor), so the destructor is declared here and the object
//   references 0x008FD544's ??1CAIStateGroup_UsesSeat@@UAE@XZ; the row's own bytes are unchanged.
// NF472 (0x008FD56A self respell, the r469a declaration-only form): retail's ~CAIStateGroup_MinionSitOnSeatBase is the implicit one, kept once at
//   0x008FD56A (both PDBs flag it compiler-generated; owner 0x008FF271 on engine/CAIStateGroup_MinionSitOnSeatBase.h). This local model's implicit copy was
//   not retail's (a lone jmp ~CAIStateGroup_UsesSeat: the model gives POwner +0x34 no destructor), so the destructor is declared here and the object
//   references 0x008FD56A's ??1CAIStateGroup_MinionSitOnSeatBase@@UAE@XZ; the row's own bytes are unchanged.
// Class (account C, 2026-12-26): the default constructor is compiler-generated in Ego_r.pdb and FableWin.pdb. The object of CAIStateGroup_MinionSitOutside::Alloc 0x00902D95 writes it, together with
//   the class table, so this row includes that file and has no code of its own.
#include "../src/compiled/00/90/CAIStateGroupMinionSitOutside_Alloc_00902d95.cpp"
