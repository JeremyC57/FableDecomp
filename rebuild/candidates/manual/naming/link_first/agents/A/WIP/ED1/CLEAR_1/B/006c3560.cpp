// std::map<CCharString, CCountedPointer<C3DSkeletalMorphTarget> >::clear() -- STLport 4.6 _map.h clear(): _M_t.clear() inline (when the tree holds nodes, _M_erase 0x004AD690 on the root,
//   then the header's left / parent / right reset and the count zeroed)
// Leaf: ?clear@?$map@VCCharString@@V?$CCountedPointer@VC3DSkeletalMorphTarget@@@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@V?$CCountedPointer@VC3DSkeletalMorphTarget@@@@@std@@@4@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006C3560, 51-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (LF21, LF21_RTCLEAR_6): the tree type is the proven callee's: 0x004AD690 is STLport _M_erase of map<CCharString, CCountedPointer<C3DSkeletalMorphTarget> > (landed, see
//   that row; GEN3 AGENT_ROWS callee_fixes_T). An exe scan of every rel32 call to it finds exactly two bodies of the 51-byte clear shape (all
//   bytes but the call displacement), 0x004ADC70 and 0x006C3560 (no identical-code folding): the container's clear (STLport's inline forwarder
//   to _M_t.clear(), emitted out of line with the tree's body) and the tree's own _Rb_tree::clear.
// Order: VC7.1 writes a called function before its caller into the object, so the lower address 0x004ADC70 is the tree's own clear and the higher one 0x006C3560 the container's
//   (two units, world.obj and skeletal_morph_resource_manager.obj; the later unit brings the container's clear). Trials and table: CLEAR_ORDER in the notes of the kit. The two rows had these names the other way round.
// Form note: FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY leaves _M_erase declared only, so the unit calls the owner row 0x004AD690 instead of emitting
//   a pick-any copy.
// Declarations: classes the row names only by pointer or as a template argument are forward-declared.
// Was the stand-in free function CTCCarryable_OnKill over a local model (group-1 collision).
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CCountedPointer.h"
class C3DSkeletalMorphTarget;

template void std::map<CCharString, CCountedPointer<C3DSkeletalMorphTarget> >::clear();
