// CSpecialEffectsDef::CSpecialEffectsDef() -- the compiler-generated default constructor: base CSubDefClassBase() (out of line), this
//   class's vftable, then the member SpecialEffectsMap (CSpecialEffectsStringMap, +0x28) whose implicit ctor expands to the out-of-line
//   STLport map() 0x004533C5; returns this
// Leaf: ??0CSpecialEffectsDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00454629, 26 bytes, thiscall, plain `ret` (size-optimised def module); stores vftable 0x0123300C
//   (??_7CSpecialEffectsDef@@6B@, 25 slots), so this TU also emits the pick-any ??_GCSpecialEffectsDef@@UAEPAXI@Z (retail 0x00454647).
// Port (DEF49, R48-2 / T3 nf303): was a row-local model binding the made-up ??0CMember_004533c5@@QAE@XZ at map(); now engine/CSpecialEffectsDef.h
//   (FABLE_RETAIL_CSPECIALEFFECTSDEF_DEF_OVERRIDES: Transfer slot 18, GetSizeofClass slot 20; _COPY: Copy slot 19, so the class is not
//   abstract). Default ctor and dtor are implicit: Ego_r.pdb / FableWin.pdb mark ~CSpecialEffectsDef `compiler-generated`.
// Callees: CSubDefClassBase::CSubDefClassBase 0x0044C0C0 (??0CSubDefClassBase@@QAE@XZ, landed); std::map<unsigned long,long>::map()
//   0x004533C5 (??0?$map@KJU?$less@K@std@@V?$allocator@U?$pair@$$CBKJ@std@@@2@@std@@QAE@XZ, FableWin.pdb, landed).
// Shape: FABLE_RETAIL_CSUBDEFCLASSBASE_IMPLICIT_DTOR (Ego_r.pdb + FableWin.pdb: ~CSubDefClassBase is `public virtual compiler-generated`)
//   makes the base dtor implicit; VC7.1 /Os then expands the implicit ~CSpecialEffectsDef inside ??_GCSpecialEffectsDef as retail does
//   (with the user-declared inline base dtor it called ~CSpecialEffectsDef out of line; DEF48 held/sm_b).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSUBDEFCLASSBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_COPY
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_DEF_OVERRIDES
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_CTOR_NOINLINE
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#include "engine/CSpecialEffectsDef.h"
#pragma optimize("s", on)   // after the include: the header's inline base COMDATs (??_GCDefPointeeBase) keep retail's /O2 bodies
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit the implicit default constructor (this row's leaf), the vftable and its scalar
// deleting destructor. Internal to this TU (anonymous namespace); never called.
void EmitCSpecialEffectsDef()
{
    delete new CSpecialEffectsDef;
}
}
