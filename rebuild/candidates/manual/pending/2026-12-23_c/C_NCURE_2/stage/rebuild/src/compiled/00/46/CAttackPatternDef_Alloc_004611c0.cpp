// CAttackPatternDef::Alloc() -- the def factory: new CAttackPatternDef (operator new 0x00BFEA1A, 0x48 bytes), then a tail jump to the implicit default constructor 0x004584C7 when the block is not null
// Leaf: ?Alloc@CAttackPatternDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x004611C0, 22 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CAttackPatternDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Shape: `return new CAttackPatternDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CAttackPatternDef::CAttackPatternDef() 0x004584C7 (??0CAttackPatternDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row).
// Overrides: both PDBs' CAttackPatternDef type records declare Transfer / Copy / GetSizeofClass; the retail RTTI vftable placement (labels_rtti_port.tsv):
//   Transfer 0x0046C284 (Ego_r.pdb + FableWin.pdb), Copy 0x004611A1 (Ego_r.pdb + FableWin.pdb), GetSizeofClass 0x004584E4 (FableWin.pdb name set only: one PDB).
// Constructor: compiler-generated in the type records of Ego_r.pdb and FableWin.pdb, so the class declares none. VC7.1 writes it here (0x004584C7) with the class table and the
//   functions behind it; 0x004584C7, 0x004584E8 and 0x00458504 are thin rows of this file. The class is that of engine/CAttackPatternDef.h.
#ifdef _MSC_VER
#pragma optimize("s", on)   // size unit: the constructor and the destructors that VC7.1 writes here are the size copies of Fable.exe
#endif
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_COMBAT_MANAGER_DEFENDER_TRACE_PASS32
#include "engine/CAttackPatternDef.h"

CDefClassBase* FABLE_FASTCALL CAttackPatternDef::Alloc()
{
    return new CAttackPatternDef;
}
