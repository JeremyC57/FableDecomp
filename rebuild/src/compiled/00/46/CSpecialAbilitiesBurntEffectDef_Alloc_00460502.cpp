// CSpecialAbilitiesBurntEffectDef::Alloc() -- the def factory: new CSpecialAbilitiesBurntEffectDef (operator new 0x00BFEA1A, 0x54 bytes), then a tail jump to the implicit default constructor 0x00457E3A when the block is not null
// Leaf: ?Alloc@CSpecialAbilitiesBurntEffectDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x00460502, 22 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CSpecialAbilitiesBurntEffectDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Shape: `return new CSpecialAbilitiesBurntEffectDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CSpecialAbilitiesBurntEffectDef::CSpecialAbilitiesBurntEffectDef() 0x00457E3A (??0CSpecialAbilitiesBurntEffectDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row).
// Overrides: both PDBs' CSpecialAbilitiesBurntEffectDef type records declare Transfer / Copy / GetSizeofClass; the retail RTTI vftable placement (labels_rtti_port.tsv):
//   Transfer 0x0046A742 (Ego_r.pdb + FableWin.pdb), Copy 0x004604CA (Ego_r.pdb + FableWin.pdb), GetSizeofClass 0x00457E57 (FableWin.pdb name set only: one PDB).
// Constructor: compiler-generated in the type records of Ego_r.pdb and FableWin.pdb, so the class declares none. VC7.1 writes it here (0x00457E3A) with the class table and the
//   functions behind it; 0x00457E3A, 0x00457E5B and 0x00457E77 are thin rows of this file. The class is that of engine/CTCBurntEffect.h.
#ifdef _MSC_VER
#pragma optimize("s", on)   // size unit: the constructor and the destructors that VC7.1 writes here are the size copies of Fable.exe
#endif
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSPECIALABILITIESBURNTEFFECTDEF_CLASS
#define FABLE_RETAIL_CSPECIALABILITIESBURNTEFFECTDEF_IMPLICIT_CTOR
#include "engine/CTCBurntEffect.h"

CDefClassBase* FABLE_FASTCALL CSpecialAbilitiesBurntEffectDef::Alloc()
{
    return new CSpecialAbilitiesBurntEffectDef;
}
