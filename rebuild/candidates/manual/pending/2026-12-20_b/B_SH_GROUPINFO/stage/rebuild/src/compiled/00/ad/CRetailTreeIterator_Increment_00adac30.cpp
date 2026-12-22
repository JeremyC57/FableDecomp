// std::_Rb_tree_iterator<pair<const unsigned long, CVertexGroupBlockOptimiser::CGroupInfo> >::operator++() -- step to the successor node
// Leaf: ??E?$_Rb_tree_iterator@U?$pair@$$CBKVCGroupInfo@CVertexGroupBlockOptimiser@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKVCGroupInfo@CVertexGroupBlockOptimiser@@@std@@@2@@std@@QAEAAU01@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00ADAC30, oracle length 62 bytes.
// Retail bytes:  mov eax,ecx ; mov edx,[eax] ; mov ecx,[edx+0Ch] ; test ecx,ecx ; je P ; (descend left from the right child) ; mov [eax],ecx ; ret ; P: push esi ; mov esi,[edx+4] ; (climb while node is its parent's right) ; cmp [edx+0Ch],esi ; je K ; mov [eax],esi ; pop esi ; ret ; K: mov [eax],edx ; pop esi ; ret
// Dinkumware-shaped `_Inc` on the retail node {flag, parent, left, right, value}: a node with a
// right child goes to the leftmost node of that subtree; otherwise it climbs while it is its
// parent's right child and steps to that parent unless it already is the node's right child (the
// end() case). Returns `*this`. Byte-identical per instantiation; this is the copy at this
// address. One of 48 bodies of this shape.
// Model: the shared engine headers with their opt-ins.
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_INC_OUTOFLINE
#define FABLE_RETAIL_CVERTEXGROUPBLOCKOPTIMISER_PASS30
#define FABLE_RETAIL_CVERTEXGROUPBLOCKOPTIMISER_CGROUPINFO
#include "engine/CVertexGroupBlockOptimiser.h"
#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
template std::_Rb_tree_iterator<std::pair<const unsigned long, CVertexGroupBlockOptimiser::CGroupInfo>, std::_Nonconst_traits<std::pair<const unsigned long, CVertexGroupBlockOptimiser::CGroupInfo> > >& std::_Rb_tree_iterator<std::pair<const unsigned long, CVertexGroupBlockOptimiser::CGroupInfo>, std::_Nonconst_traits<std::pair<const unsigned long, CVertexGroupBlockOptimiser::CGroupInfo> > >::operator++();
