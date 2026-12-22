// CSpecialAbilitiesEnflameDef::~CSpecialAbilitiesEnflameDef() -- the compiler-generated destructor: RadiusOfEffect (+0x98) is freed, then the base destructor
// Leaf: ??1CSpecialAbilitiesEnflameDef@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045775A, thiscall; size-optimised def TU
// Identity: its only caller is the scalar deleting destructor 0x0045773E, slot 0 of vtable 0x01234334 (RTTI .?AVCSpecialAbilitiesEnflameDef@@); Ego_r.pdb and FableWin.pdb
//   both hold ??1CSpecialAbilitiesEnflameDef@@UAE@XZ, flagged compiler-generated. Retail stores no vftable of the class.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSPECIALABILITIESENFLAMEDEF_TRANSFER
#define FABLE_RETAIL_CSPECIALABILITIESENFLAMEDEF_COPY_DECLS
#define FABLE_RETAIL_CSPECIALABILITIESENFLAMEDEF_DEF_OVERRIDES
#include "engine/CSpecialAbilitiesEnflameDef.h"
#pragma optimize("s",on)
// (the pragma follows the includes: the header inline copies this TU emits keep the default optimisation)

// Emission harness (not a retail function): a qualified call makes VC7.1 emit the implicit destructor's COMDAT.
void DestroyCSpecialAbilitiesEnflameDef(CSpecialAbilitiesEnflameDef* def)
{
    def->CSpecialAbilitiesEnflameDef::~CSpecialAbilitiesEnflameDef();
}
