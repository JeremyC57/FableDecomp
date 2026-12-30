// std::_Rb_tree::_M_copy(_Rb_tree_node* x, _Rb_tree_node* p) -- STLport structural tree copy: clone x under p, recurse into each right subtree, walk the left spine iteratively; returns the cloned top
// Leaf: ?_M_copy@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@M@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@M@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@M@std@@@3@@std@@AAEPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@M@std@@@2@PAU32@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A547C0, length 207 bytes, `ret 8`.
// Callers: itself (0x00A54816, 0x00A54868) and the tree's operator= 0x00A54A90. Callees: malloc 0x00BFEA0E (STLport's malloc node allocator, 0x18-byte
//   nodes), CCharString copy ctor 0x0099EC30.
// Node (0x18 bytes): color byte +0, parent +4, left +8, right +0xC, value pair<const CCharString, 4-byte value> at +0x10
//   (key string +0x10, value +0x14). The mapped type is `float`: the map is C3DAnimationStats::TimingEvents
//   (these bytes copy it as one word).
// Label correction: catalogued as `TreeNode_CloneRecursive`; the body is STLport `_Rb_tree::_M_copy`.
// Shape: STLport 4.x `_M_copy` verbatim with `_M_clone_node` / `_M_create_node` inlined: allocate, placement copy of the
//   value (null test on &node->value), then the color byte and the two zero child links, parent link; `this` is parked in
//   the `push ecx` frame word and `__top` in the dead `x` argument slot across the loop.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_MCOPY_BODY
#include "fable_string.h"
#include "stlport/fable_map.h"
typedef std::pair<const CCharString, float> CTimingEvent;   // C3DAnimationStats::TimingEvents
template std::_Rb_tree_node<CTimingEvent>* std::_Rb_tree<CCharString, CTimingEvent, std::_Select1st<CTimingEvent>, std::less<CCharString>, std::allocator<CTimingEvent> >::_M_copy(std::_Rb_tree_node<CTimingEvent>*, std::_Rb_tree_node<CTimingEvent>*);
