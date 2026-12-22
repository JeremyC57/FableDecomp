// CMaterialDef::~CMaterialDef() -- the compiler-generated destructor: the map destructor 0x0045185F (+0x8C), then the five vectors are freed, then the base destructor
// Leaf: ??1CMaterialDef@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00455D44, thiscall; size-optimised def TU
// Identity: its only caller is the scalar deleting destructor 0x00455D28, slot 0 of vtable 0x012336DC (RTTI .?AVCMaterialDef@@); Ego_r.pdb and FableWin.pdb
//   both hold ??1CMaterialDef@@UAE@XZ, flagged compiler-generated. Retail stores no vftable of the class.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CMATERIALDEF_RTTI_DECLS
#define FABLE_RETAIL_CMATERIALDEF_DEF_OVERRIDES
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "engine/CMaterialDef.h"
#pragma optimize("s",on)
// (the pragma follows the includes: the header inline copies this TU emits keep the default optimisation)

// Emission harness (not a retail function): a qualified call makes VC7.1 emit the implicit destructor's COMDAT.
void DestroyCMaterialDef(CMaterialDef* def)
{
    def->CMaterialDef::~CMaterialDef();
}
