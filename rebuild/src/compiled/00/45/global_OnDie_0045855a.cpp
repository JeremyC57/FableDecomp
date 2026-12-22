// CObjectFamilyDef::~CObjectFamilyDef() -- the compiler-generated destructor: Objects (+0x3C) is freed, then the base destructor
// Leaf: ??1CObjectFamilyDef@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045855A, thiscall; size-optimised def TU
// Identity: its only caller is the scalar deleting destructor 0x0045853E, slot 0 of vtable 0x01234A84 (RTTI .?AVCObjectFamilyDef@@); Ego_r.pdb and FableWin.pdb
//   both hold ??1CObjectFamilyDef@@UAE@XZ, flagged compiler-generated. Retail stores no vftable of the class.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_REWARD_PICKUP_PASS27
#define FABLE_RETAIL_COBJECTFAMILYDEF_HP28_DECLS
#define FABLE_RETAIL_COBJECTFAMILYDEF_HP29_DECLS
#define FABLE_RETAIL_COBJECTFAMILYDEF_DEF_OVERRIDES
#include "engine/CParentDefClassBase.h"
#include "stlport/fable_containers.h"
#include "engine/CObjectFamilyDef.h"
#pragma optimize("s",on)
// (the pragma follows the includes: the header inline copies this TU emits keep the default optimisation)

// Emission harness (not a retail function): a qualified call makes VC7.1 emit the implicit destructor's COMDAT.
void DestroyCObjectFamilyDef(CObjectFamilyDef* def)
{
    def->CObjectFamilyDef::~CObjectFamilyDef();
}
