// CSpecialAbilitiesFireballSpellDef::Alloc() -- the def factory: new CSpecialAbilitiesFireballSpellDef (operator new 0x00BFEA1A, 0x54 bytes), then a tail jump to the implicit default constructor 0x00457B35 when the block is not null
// Leaf: ?Alloc@CSpecialAbilitiesFireballSpellDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x00460289, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CSpecialAbilitiesFireballSpellDef@@SIPAVCDefClassBase@@XZ;
//   push 0x54 = sizeof(CSpecialAbilitiesFireballSpellDef) (retail push; the header asserts no size). Shape: `return new CSpecialAbilitiesFireballSpellDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CSpecialAbilitiesFireballSpellDef::CSpecialAbilitiesFireballSpellDef() 0x00457B35 (??0CSpecialAbilitiesFireballSpellDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
// Constructor: compiler-generated in the type records of Ego_r.pdb and FableWin.pdb, so the class declares none. VC7.1 writes it here (0x00457B35) with the class table and the
//   functions behind it; 0x00457B35, 0x00457B56 and 0x00457B72 are thin rows of this file. The class is that of engine/CSpecialAbilitiesFireballSpellDef.h.
#ifdef _MSC_VER
#pragma optimize("s", on)   // size unit: the constructor and the destructors that VC7.1 writes here are the size copies of Fable.exe
#endif
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSPECIALABILITIESFIREBALLSPELLDEF_MEMBERS
#define FABLE_RETAIL_CSPECIALABILITIESFIREBALLSPELLDEF_IMPLICIT_CTOR
#include "engine/CSpecialAbilitiesFireballSpellDef.h"

CDefClassBase* FABLE_FASTCALL CSpecialAbilitiesFireballSpellDef::Alloc()
{
    return new CSpecialAbilitiesFireballSpellDef;
}
