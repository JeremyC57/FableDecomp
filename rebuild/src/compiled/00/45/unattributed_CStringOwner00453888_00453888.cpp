// CSpecialEffectsStringMap::CSpecialEffectsStringMap() -- the compiler-generated default constructor of the shared header class: its only
//   member ContainmentMap (std::map<unsigned long, long> at +0) constructed by the out-of-line STLport map() 0x004533C5; returns this
// Leaf: ??0CSpecialEffectsStringMap@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00453888, 12 bytes, thiscall, plain `ret` (size-optimised def module).
// Name (DEF48, PRIORITY def48 / R47-4): FableWin.pdb 0x019354B8 ??0CSpecialEffectsStringMap@@QAE@XZ (one PDB; its partner
//   ??1CSpecialEffectsStringMap@@QAE@XZ is FableWin 0x01935524, retail 0x00453894 `jmp ~_Rb_tree 0x004518E1`). Ego_r.pdb
//   CSpecialEffectsStringMap { map<unsigned long, long> ContainmentMap; } (engine/CSpecialEffectsDef.h). Was the made-up
//   ??0CStringOwner_00453888@@QAE@XZ on a row-local model calling the made-up ??0CMember_004533c5Member@@QAE@XZ.
// Callees: std::map<unsigned long, long>::map() 0x004533C5 (??0?$map@KJU?$less@K@std@@V?$allocator@U?$pair@$$CBKJ@std@@@2@@std@@QAE@XZ,
//   FableWin.pdb; landed row).
// Shape: the 0x004533C5 recipe (FABLE_RETAIL_STLP_MAP + FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE) with FABLE_RETAIL_STLP_MAP_CTOR_NOINLINE,
//   so this size TU calls map() out of line as retail does. The class declares no constructor (R1: implicit).
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_CTOR_NOINLINE
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#include "engine/CSpecialEffectsDef.h"
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit the implicit default constructor (this row's leaf). Internal to this TU
// (anonymous namespace); never called.
void EmitCSpecialEffectsStringMap()
{
    delete new CSpecialEffectsStringMap;
}
}
