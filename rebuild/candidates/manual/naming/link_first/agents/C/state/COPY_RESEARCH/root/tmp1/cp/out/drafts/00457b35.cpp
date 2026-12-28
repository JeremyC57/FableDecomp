// CSpecialAbilitiesFireballSpellDef::CSpecialAbilitiesFireballSpellDef() -- the def constructor: the out-of-line CParentDefClassBase() 0x00430370, the CSpecialAbilitiesFireballSpellDef vtable, then the empty StaminaCost vector
// Leaf: ??0CSpecialAbilitiesFireballSpellDef@@QAE@XZ
// Retail: Fable.exe @ 0x00457B35. Identity: the vtable it stores, 0x012345A4, is RTTI .?AVCSpecialAbilitiesFireballSpellDef@@ :
//   CParentDefClassBase (ghidra_out/rtti_bases.tsv); Ego_r.pdb / FableWin.pdb ??0CSpecialAbilitiesFireballSpellDef@@QAE@XZ.
// Callees: CParentDefClassBase::CParentDefClassBase 0x00430370 (Ego_r.pdb / FableWin.pdb ??0CParentDefClassBase@@QAE@XZ).
// Model: the shared engine/CSpecialAbilitiesFireballSpellDef.h (hdr overlay opt-in FABLE_RETAIL_CSPECIALABILITIESFIREBALLSPELLDEF_MEMBERS
//   declares the constructor and the overrides) over engine/CParentDefClassBase.h.
#ifdef _MSC_VER
#pragma optimize("s", on)   // size unit: its implicit destructor and deleting destructor are the size copies of Fable.exe
#endif
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSPECIALABILITIESFIREBALLSPELLDEF_MEMBERS
#include "engine/CSpecialAbilitiesFireballSpellDef.h"

CSpecialAbilitiesFireballSpellDef::CSpecialAbilitiesFireballSpellDef()
{
}
