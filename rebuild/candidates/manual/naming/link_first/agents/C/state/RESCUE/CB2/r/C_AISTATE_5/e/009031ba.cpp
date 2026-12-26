// CAIStateGroup_WhisperPotionCombat::CAIStateGroup_WhisperPotionCombat() -- base CAIStateGroup_EnemyCreatureBase(), own vtable, then the empty TrapThings vector
// Leaf: ??0CAIStateGroup_WhisperPotionCombat@@QAE@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) @ 0x009031BA, 29 bytes, thiscall, `ret`.
// Identity: stores own vtable 0x0128D5EC (RTTI .?AVCAIStateGroup_WhisperPotionCombat@@, base chain CAIStateGroup_EnemyCreatureBase : CAIStateGroupBase : CBaseClass); Ego_r.pdb / FableWin.pdb ??0CAIStateGroup_WhisperPotionCombat@@QAE@XZ.
// Callees: CAIStateGroup_EnemyCreatureBase::CAIStateGroup_EnemyCreatureBase 0x008FF720 (??0CAIStateGroup_EnemyCreatureBase@@QAE@XZ).
// Layout: engine/CAIStateGroupBase.h's retail branch; the zeroed words are the STLport vector<CIntelligentPointer<CThing> > TrapThings +0x1C
//   (three pointers each, 12 bytes; Ego_r.pdb's Dinkumware vectors are 16), whose inline default ctors run after the own vtable store.
// History: generated in a chunk batch over CBase_008ff720 with an invented `SZeroed` member; re-authored on the PDB members in naming
//   wave 32 (family aisg).
// NF471 (T3 nf303 0x008FD288, the r469a declaration-only form): retail's ~CAIStateGroup_EnemyCreatureBase is the implicit one, kept once at 0x008FD769
//   (both PDBs flag it compiler-generated; owner 0x008FF744 on engine/CAIStateGroup_EnemyCreatureBase.h). This local model's implicit copy was not retail's (the
//   19-byte ~CAIStateGroupBase shape: the model gives PTargetThing no destructor), so the destructor is declared here and the object
//   references 0x008FD769's ??1CAIStateGroup_EnemyCreatureBase@@UAE@XZ; the row's own bytes are unchanged.
// Class (account C, 2026-12-26): the default constructor is compiler-generated in Ego_r.pdb and FableWin.pdb. The object of
//   CAIStateGroup_WhisperPotionCombat::Alloc 0x00903479 writes it, together with the class table, so this row includes that file and has no code of its own.
#include "../src/compiled/00/90/CAIStateGroupWhisperPotionCombat_Alloc_00903479.cpp"
