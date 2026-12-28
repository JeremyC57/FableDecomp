// CSpecialAbilitiesBurntEffectDef::CSpecialAbilitiesBurntEffectDef() -- the def constructor: the out-of-line CParentDefClassBase() 0x00430370, the CSpecialAbilitiesBurntEffectDef vtable, then the members' constructors
// Leaf: ??0CSpecialAbilitiesBurntEffectDef@@QAE@XZ
// Retail: Fable.exe @ 0x00457E3A. Identity: the vtable it stores, 0x012346DC, is RTTI .?AVCSpecialAbilitiesBurntEffectDef@@ : CParentDefClassBase
//   (ghidra_out/rtti_bases.tsv); Ego_r.pdb / FableWin.pdb ??0CSpecialAbilitiesBurntEffectDef@@QAE@XZ.
// Callees: CParentDefClassBase::CParentDefClassBase 0x00430370 (Ego_r.pdb / FableWin.pdb ??0CParentDefClassBase@@QAE@XZ), the shared
//   engine/CParentDefClassBase.h retail model.
// Layout: Ego_r.pdb CSpecialAbilitiesBurntEffectDef members, at the retail offsets (the retail CParentDefClassBase is 0x39 bytes and STLport containers
//   are smaller than the Ego_r Dinkumware ones). The shared model is in engine/CTCBurntEffect.h.
#ifdef _MSC_VER
#pragma optimize("s", on)   // size unit: its implicit destructor and deleting destructor are the size copies of Fable.exe
#endif
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSPECIALABILITIESBURNTEFFECTDEF_CLASS
#include "engine/CTCBurntEffect.h"         // CSpecialAbilitiesBurntEffectDef (guarded opt-in)

CSpecialAbilitiesBurntEffectDef::CSpecialAbilitiesBurntEffectDef()
{
}
