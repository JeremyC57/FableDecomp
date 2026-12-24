// COpinionPersonalityDef::`scalar deleting destructor'(unsigned int) -- slot 0 of the class table 0x01233F8C: run the destructor 0x00456FD8, then free the object when flag bit 0 is set
// Leaf: ??_GCOpinionPersonalityDef@@UAEPAXI@Z
// Name: written by the compiler; Ego_d.pdb has it, Ego_r.pdb 0x0045F3FF and FableWin.pdb 0x0193E269 have the ??_E form.
// TU: VC7.1 writes it beside the class table, in the unit of 0x00456FD8, included below with no code of its own (Option S).
// COpinionPersonalityDef::~COpinionPersonalityDef() -- free the array of personality traits, then destroy the attitude map and the def base
// Leaf: ??1COpinionPersonalityDef@@UAE@XZ
// Name: Ego_r.pdb 0x0045F3D9, FableWin.pdb 0x0193E299. The function stores the class table 0x01233F8C.
// Callees: operator delete[] 0x00BFEB1C, the destructor of std::map<EOpinionAttitudeType, bool> 0x00451A03, ~CParentDefClassBase 0x00430300.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_COPINIONPERSONALITYDEF_ATTITUDEMAP
#define FABLE_RETAIL_COPINIONPERSONALITYDEF_RETAIL_SIZE
#define FABLE_RETAIL_COPINIONPERSONALITYDEF_COPY_DECLS
#define FABLE_RETAIL_COPINIONPERSONALITYDEF_DEF_OVERRIDES
#define FABLE_RETAIL_COPINIONPERSONALITYDEF_DTOR_DECL
#include "engine/COpinionPersonalityDef.h"
void __cdecl operator delete[](void* p);
#pragma optimize("s", on)
template <> std::map<EOpinionAttitudeType, bool>::~map();   // 0x00451A03

COpinionPersonalityDef::~COpinionPersonalityDef()
{
    delete[] PersonalityTraits;
    PersonalityTraits = 0;
}
