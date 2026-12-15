// C3DAnimationInterpolator::C3DAnimationInterpolator(const C3DAnimationBlendState& from, const C3DAnimationBlendState& to) -- CBase, this class's vtable, then the two blend-state members copy-constructed inline (each: its vtable, the counted animation at +4 with the reference count at animation+4 bumped when set)
// Leaf: ??0C3DAnimationInterpolator@@QAE@ABVC3DAnimationBlendState@@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00550A20, length 63 bytes.
// Callees: CBaseClass::CBaseClass @ 0x0099A2D0. Vtables: 0x01239840 = C3DAnimationInterpolator (this class), 0x01239838 = C3DAnimationBlendState (both members, the constant
// kept in ecx). Shape: the first argument's animation is loaded before the vtable stores, each member's `test eax,eax ; mov [member+4],eax ; je ; inc [eax+4]`
// bumps the count after the store; `this` is returned. The chunk label "CEnginePrimitiveAnimation" is propagated; the classes are named through rtti-vtables.tsv.
// Owner port (plan 3 kit o03, advisor r20 finding r20-3): this row defined the two-state constructor strongly on row-local models
//   (SCountedAnimation_00550a20 / C3DAnimationBlendState / C3DAnimationInterpolator), while landed 0x0064E978 and 0x005B9641 emit it
//   pick-any and 0x005502E0 defined it strongly too (made inline in this kit): a link-level duplicate (LNK2005). It now takes the shared header's inline body
//   (engine/C3DAnimationInterpolator.h FABLE_RETAIL_CLOTHING_INTERPOLATOR_STATE_CTOR_PASS33, 0x005B9641's text; FableWin.pdb
//   ??0C3DAnimationInterpolator@@QAE@ABVC3DAnimationBlendState@@0@Z, member names StartState / EndState from both PDBs), and a
//   scaffolding helper calls it with inlining off (a constructor has no address to take, unlike kit r16's members), so this object
//   emits the same pick-any COMDAT as those rows: comdat_cmp IDENTICAL against all three. The bytes are the same.
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_GENERATED_SPECIALS_PASS23
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_TYPED_DATA
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CLOTHING_INTERPOLATOR_STATE_CTOR_PASS33
#include "engine/C3DAnimationInterpolator.h"
#ifdef _MSC_VER
#pragma inline_depth(0)   // Fidelity: scaffolding, not retail: the helper below calls the constructor instead of expanding it
#endif
namespace {   // Fidelity: scaffolding, not retail (emits the inline constructor's COMDAT; never called)
C3DAnimationInterpolator* MakeInterpolator(const C3DAnimationBlendState& start, const C3DAnimationBlendState& end) { return new C3DAnimationInterpolator(start, end); }
}
#ifdef _MSC_VER
#pragma inline_depth()   // Fidelity: scaffolding, not retail: the default depth again for everything after the helper
#endif
