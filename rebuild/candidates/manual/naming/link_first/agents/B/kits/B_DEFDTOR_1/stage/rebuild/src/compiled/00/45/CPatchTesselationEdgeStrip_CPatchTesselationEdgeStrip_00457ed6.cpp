// CSpecialAbilitiesElectrocutedEffectDef::~CSpecialAbilitiesElectrocutedEffectDef() -- the compiler-generated destructor: HighlightColor (+0x54) and Color (+0x48) are freed, then the base destructor
// Leaf: ??1CSpecialAbilitiesElectrocutedEffectDef@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00457ED6, thiscall; size-optimised def TU
// Identity: its only caller is the scalar deleting destructor 0x00457EBA, slot 0 of vtable 0x01234744 (RTTI .?AVCSpecialAbilitiesElectrocutedEffectDef@@); Ego_r.pdb and FableWin.pdb
//   both hold ??1CSpecialAbilitiesElectrocutedEffectDef@@UAE@XZ, flagged compiler-generated. Retail stores no vftable of the class.
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CSpecialAbilitiesElectrocutedEffectDef.h"
#pragma optimize("s",on)
// (the pragma follows the includes: the header inline copies this TU emits keep the default optimisation)

// Emission harness (not a retail function): a qualified call makes VC7.1 emit the implicit destructor's COMDAT.
void DestroyCSpecialAbilitiesElectrocutedEffectDef(CSpecialAbilitiesElectrocutedEffectDef* def)
{
    def->CSpecialAbilitiesElectrocutedEffectDef::~CSpecialAbilitiesElectrocutedEffectDef();
}
