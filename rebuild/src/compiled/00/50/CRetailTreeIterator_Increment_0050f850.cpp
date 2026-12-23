// std::_Rb_tree_iterator<std::pair<CThingBuilding* const, std::list<CThingAICreature*> > >::operator++() -- step to the successor node
// Leaf: ??E?$_Rb_tree_iterator@U?$pair@QAVCThingBuilding@@V?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@@std@@U?$_Nonconst_traits@U?$pair@QAVCThingBuilding@@V?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@@std@@@2@@std@@QAEAAU01@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0050F850, oracle length 62 bytes.
// Called by insert_unique 0x0051B1E0 of the same tree.
// Retail bytes:  mov eax,ecx ; mov edx,[eax] ; mov ecx,[edx+0Ch] ; test ecx,ecx ; je P ; (descend left from the right child) ; mov [eax],ecx ; ret ; P: push esi ; mov esi,[edx+4] ; (climb while node is its parent's right) ; cmp [edx+0Ch],esi ; je K ; mov [eax],esi ; pop esi ; ret ; K: mov [eax],edx ; pop esi ; ret
// STLport's `_M_increment` on the node {colour, parent, left, right, value}, expanded: a node with a
// right child goes to the leftmost node of that subtree; otherwise it climbs while it is its
// parent's right child and steps to that parent unless it already is the node's right child (the
// end() case). Returns `*this`. Byte-identical per instantiation; this is the copy at this
// address. One of 14 bodies of this shape.
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
class CThingBuilding;
class CThingAICreature;
typedef std::pair<CThingBuilding* const, std::list<CThingAICreature*> > TValue;
typedef std::_Rb_tree_iterator<TValue, std::_Nonconst_traits<TValue> > TIter;
template TIter& TIter::operator++();
