// CSpecialAbilitiesAssassinRushDef::~CSpecialAbilitiesAssassinRushDef() -- the compiler-generated destructor: DashDistance (+0x80) is freed, then the base destructor
// Leaf: ??1CSpecialAbilitiesAssassinRushDef@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004570B7, thiscall; size-optimised def TU
// Identity: its only caller is the scalar deleting destructor 0x0045709B, slot 0 of vtable 0x0123405C (RTTI .?AVCSpecialAbilitiesAssassinRushDef@@); Ego_r.pdb and FableWin.pdb
//   both hold ??1CSpecialAbilitiesAssassinRushDef@@UAE@XZ, flagged compiler-generated. Retail stores no vftable of the class.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSPECIALABILITIESASSASSINRUSHDEF_DEF_OVERRIDES
#include "stlport/fable_containers.h"
#include "engine/CSpecialAbilitiesAssassinRushDef.h"
#pragma optimize("s",on)
// (the pragma follows the includes: the header inline copies this TU emits keep the default optimisation)

// Emission harness (not a retail function): a qualified call makes VC7.1 emit the implicit destructor's COMDAT.
void DestroyCSpecialAbilitiesAssassinRushDef(CSpecialAbilitiesAssassinRushDef* def)
{
    def->CSpecialAbilitiesAssassinRushDef::~CSpecialAbilitiesAssassinRushDef();
}
