// NUISystem::CUILocaleGraphicsDef::~CUILocaleGraphicsDef() -- the compiler-generated destructor: HelpScreenGraphics (+0x48) is freed, then the map destructor 0x0045180F (+0x3C), then the base destructor
// Leaf: ??1CUILocaleGraphicsDef@NUISystem@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045A133, thiscall; size-optimised def TU
// Identity: its only caller is the scalar deleting destructor 0x0045A117, slot 0 of vtable 0x01235344 (RTTI .?AVCUILocaleGraphicsDef@NUISystem@@); Ego_r.pdb and FableWin.pdb
//   both hold ??1CUILocaleGraphicsDef@NUISystem@@UAE@XZ, flagged compiler-generated. Retail stores no vftable of the class.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CUILOCALEGRAPHICSDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "engine/NUISystem_CUILocaleGraphicsDef.h"
#pragma optimize("s",on)
// (the pragma follows the includes: the header inline copies this TU emits keep the default optimisation)

// Emission harness (not a retail function): a qualified call makes VC7.1 emit the implicit destructor's COMDAT.
void DestroyCUILocaleGraphicsDef(NUISystem::CUILocaleGraphicsDef* def)
{
    def->NUISystem::CUILocaleGraphicsDef::~CUILocaleGraphicsDef();
}
