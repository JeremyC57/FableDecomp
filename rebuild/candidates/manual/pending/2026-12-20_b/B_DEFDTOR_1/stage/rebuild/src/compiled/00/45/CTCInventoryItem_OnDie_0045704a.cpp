// COpinionSourceDef::~COpinionSourceDef() -- the compiler-generated destructor: OpinionProduced (+0x6C) is freed, then the map destructors 0x00451981 (+0x50) and 0x00451A44 (+0x3C), then the base destructor
// Leaf: ??1COpinionSourceDef@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045704A, thiscall; size-optimised def TU
// Identity: its only caller is the scalar deleting destructor 0x0045702E, slot 0 of vtable 0x01233FF4 (RTTI .?AVCOpinionSourceDef@@); Ego_r.pdb and FableWin.pdb
//   both hold ??1COpinionSourceDef@@UAE@XZ, flagged compiler-generated. Retail stores no vftable of the class.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_SERIALISE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_OPINION_REACTION_MASK_PASS29   // enum EOpinionReactionType
#include "engine/COpinionSourceDef.h"
#pragma optimize("s",on)
// (the pragma follows the includes: the header inline copies this TU emits keep the default optimisation)

// Emission harness (not a retail function): a qualified call makes VC7.1 emit the implicit destructor's COMDAT.
void DestroyCOpinionSourceDef(COpinionSourceDef* def)
{
    def->COpinionSourceDef::~COpinionSourceDef();
}
