// CCombatSequenceDef::~CCombatSequenceDef() -- the compiler-generated destructor: ActionList (+0x54) is freed, then the base destructor
// Leaf: ??1CCombatSequenceDef@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004588E2, thiscall; size-optimised def TU
// Identity: its only caller is the scalar deleting destructor 0x004588C6, slot 0 of vtable 0x01234BBC (RTTI .?AVCCombatSequenceDef@@); Ego_r.pdb and FableWin.pdb
//   both hold ??1CCombatSequenceDef@@UAE@XZ, flagged compiler-generated. Retail stores no vftable of the class.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOMBATSEQUENCEDEF
#include "engine/CCombatSequenceDef.h"
#pragma optimize("s",on)
// (the pragma follows the includes: the header inline copies this TU emits keep the default optimisation)

// Emission harness (not a retail function): a qualified call makes VC7.1 emit the implicit destructor's COMDAT.
void DestroyCCombatSequenceDef(CCombatSequenceDef* def)
{
    def->CCombatSequenceDef::~CCombatSequenceDef();
}
