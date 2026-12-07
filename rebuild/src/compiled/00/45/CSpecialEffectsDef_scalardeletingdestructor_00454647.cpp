// CSpecialEffectsDef::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor with the implicit
//   ~CSpecialEffectsDef expanded: ~_Rb_tree on SpecialEffectsMap (+0x28), the CDefPointeeBase vftable store and ~CResource (the
//   implicit ~CSubDefClassBase and the inline ~CDefClassBase / ~CDefPointeeBase), then operator delete when bit 0 of flags is set;
//   returns this
// Leaf: ??_GCSpecialEffectsDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00454647, 44 bytes, thiscall, `ret 4`, `pop ecx` after operator delete (size-optimised def module);
//   slot 0 of ??_7CSpecialEffectsDef@@6B@ (0x0123300C).
// Name (DEF49, R48-2 / NAME_FIXES def48): FableWin.pdb ??_GCSpecialEffectsDef@@UAEPAXI@Z (0x01935488, one PDB); Ego_r.pdb
//   ??_ECSpecialEffectsDef@@UAEPAXI@Z, the vftable slot spelling. Was the made-up free function
//   ?CSpecialEffectsDef_scalar_deleting_destructor@@YIPAXPAVCSpecialEffectsDef@@HE@Z on a row-local model binding the made-up
//   ?CMember_dtor_004518e1@@YIXPAUCMember@@@Z at ~_Rb_tree and ?g_vtbl@@3HB at the CDefPointeeBase vftable.
// Callees: std::_Rb_tree<unsigned long, pair<const unsigned long,long>, ...>::~_Rb_tree 0x004518E1 (landed); CResource::~CResource
//   0x009FC550; operator delete 0x00BFE9BC. Data: ??_7CDefPointeeBase@@6B@ 0x01230BA0.
// TU: VC7.1 emits ??_GCSpecialEffectsDef as a pick-any COMDAT beside the vftable, in a TU that constructs the class (the landed
//   header-based ??_G form, e.g. 0x0046EF6B). Everything this TU emits is a COMDAT (the ctor and dtor are implicit: Ego_r.pdb /
//   FableWin.pdb mark both base ~CSubDefClassBase and ~CSpecialEffectsDef `compiler-generated`), so it links beside the ctor row 0x00454629.
// Shape: FABLE_RETAIL_CSUBDEFCLASSBASE_IMPLICIT_DTOR is what makes VC7.1 /Os expand the implicit ~CSpecialEffectsDef here as retail does;
//   with the user-declared inline base dtor it is called out of line (DEF48 held/sm_b; R48-2). The /Os pragma follows the include so the
//   header's inline base COMDATs (??_GCDefPointeeBase) keep retail's /O2 bodies.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSUBDEFCLASSBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_COPY
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_DEF_OVERRIDES
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_CTOR_NOINLINE
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#include "engine/CSpecialEffectsDef.h"
#pragma optimize("s", on)
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit the vftable and its scalar deleting destructor (this row's leaf). Internal to
// this TU (anonymous namespace); never called.
void EmitCSpecialEffectsDefDeletingDestructor()
{
    delete new CSpecialEffectsDef;
}
}
