// CHeroAbilityDef::~CHeroAbilityDef() -- the compiler-generated destructor: the three vectors (+0x80, +0x70, +0x60) are freed, then the base destructor
// Leaf: ??1CHeroAbilityDef@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004560A9, thiscall; size-optimised def TU
// Identity: its only caller is the scalar deleting destructor 0x0045608D, slot 0 of vtable 0x01233974 (RTTI .?AVCHeroAbilityDef@@); Ego_r.pdb and FableWin.pdb
//   both hold ??1CHeroAbilityDef@@UAE@XZ, flagged compiler-generated. Retail stores no vftable of the class.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CHEROABILITYDEF_TRANSFER
#define FABLE_RETAIL_CHEROABILITYDEF_DEF_OVERRIDES
#include "engine/CHeroAbilityDef.h"
#pragma optimize("s",on)
// (the pragma follows the includes: the header inline copies this TU emits keep the default optimisation)

// Emission harness (not a retail function): a qualified call makes VC7.1 emit the implicit destructor's COMDAT.
void DestroyCHeroAbilityDef(CHeroAbilityDef* def)
{
    def->CHeroAbilityDef::~CHeroAbilityDef();
}
