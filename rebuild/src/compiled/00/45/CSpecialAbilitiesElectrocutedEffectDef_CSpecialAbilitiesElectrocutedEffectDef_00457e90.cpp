// CSpecialAbilitiesElectrocutedEffectDef::CSpecialAbilitiesElectrocutedEffectDef() -- the def constructor: the out-of-line CParentDefClassBase() 0x00430370, the CSpecialAbilitiesElectrocutedEffectDef vtable, then the members' constructors
// Leaf: ??0CSpecialAbilitiesElectrocutedEffectDef@@QAE@XZ
// Retail: Fable.exe @ 0x00457E90. Identity: the vtable it stores, 0x01234744, is RTTI .?AVCSpecialAbilitiesElectrocutedEffectDef@@ : CParentDefClassBase
//   (ghidra_out/rtti_bases.tsv); Ego_r.pdb / FableWin.pdb ??0CSpecialAbilitiesElectrocutedEffectDef@@QAE@XZ.
// Callees: CParentDefClassBase::CParentDefClassBase 0x00430370 (Ego_r.pdb / FableWin.pdb ??0CParentDefClassBase@@QAE@XZ), the shared
//   engine/CParentDefClassBase.h retail model.
// Layout: Ego_r.pdb CSpecialAbilitiesElectrocutedEffectDef members, at the retail offsets (the retail CParentDefClassBase is 0x39 bytes and STLport containers
//   are smaller than the Ego_r Dinkumware ones). The class is engine/CSpecialAbilitiesElectrocutedEffectDef.h.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY   // the scaffold below copies the class; the vector copy constructors stay out of this object
#include "engine/CSpecialAbilitiesElectrocutedEffectDef.h"
#pragma optimize("s", on)
namespace {
// Fidelity: scaffolding, not retail: VC7.1 emits the implicit destructor and the deleting destructor here, compiled for size as their homes
// 0x00457ED6 and 0x00457EBA. The constructor alone would emit both at speed. Never called.
void EmitCSpecialAbilitiesElectrocutedEffectDefDeletingDestructor(const CSpecialAbilitiesElectrocutedEffectDef* p)
{
    delete new CSpecialAbilitiesElectrocutedEffectDef(*p);   // implicit copy constructor: the default constructor is a landed strong row
}
}
#pragma optimize("", on)   // the constructor is speed code (16-byte aligned)

CSpecialAbilitiesElectrocutedEffectDef::CSpecialAbilitiesElectrocutedEffectDef()
{
}
