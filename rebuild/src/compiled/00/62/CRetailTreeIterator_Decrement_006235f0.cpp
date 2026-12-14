// CRetailTreeIterator::Decrement() -- red-black tree iterator operator--: predecessor node
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006235F0, oracle length 79 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  mov eax,ecx ; push edi ; mov edi,[eax] ; cmp byte ptr [edi],0 ; jne L ; mov ecx,[edi+4] ; cmp [ecx+4],edi ; jne L ; mov edi,[edi+0Ch] ; mov [eax],edi ; pop edi ; ret ; L: push esi ; mov esi,[edi+8] ; test esi,esi ; je P ; (descend right from the left child) ; mov [eax],esi ; pop esi ; pop edi ; ret ; P: (climb while node is its parent's left) ; pop esi ; mov [eax],edx ; pop edi ; ret
// Dinkumware-shaped `_Dec` on the retail node {flag, parent, left, right, value}: the head node
// (flag 0 and parent->parent == node) steps to its right child (the maximum); a node with a left
// child goes to the rightmost node of that subtree; otherwise it climbs while it is its parent's
// left child. Returns `*this`. Every instantiation emits a byte-identical copy; this file is the
// copy at this address. One of 72 bodies of this shape.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/006224c0/respell/006235f0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??F?$_Rb_tree_iterator@U?$pair@QAVCThing@@PAVCComponent@NUISystem@@@std@@U?$_Nonconst_traits@U?$pair@QAVCThing@@PAVCComponent@NUISystem@@@std@@@2@@std@@QAEAAU01@XZ
// Flags: /Gr
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#include "stlport/fable_map.h"
class CThing; namespace NUISystem { class CComponent; }
typedef std::pair<CThing* const,NUISystem::CComponent*> QuestEntry;
typedef std::_Rb_tree_iterator<QuestEntry,std::_Nonconst_traits<QuestEntry> > QuestIterator;
template QuestIterator& QuestIterator::operator--();
