// Leaf: ??F?$_Rb_tree_iterator@U?$pair@$$CBKVTSpeechGroupInfo@CombatDialogueManager@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKVTSpeechGroupInfo@CombatDialogueManager@@@std@@@2@@std@@QAEAAU01@XZ
// CRetailTreeIterator::Decrement() -- red-black tree iterator operator--: predecessor node
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008AED60, oracle length 79 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  mov eax,ecx ; push edi ; mov edi,[eax] ; cmp byte ptr [edi],0 ; jne L ; mov ecx,[edi+4] ; cmp [ecx+4],edi ; jne L ; mov edi,[edi+0Ch] ; mov [eax],edi ; pop edi ; ret ; L: push esi ; mov esi,[edi+8] ; test esi,esi ; je P ; (descend right from the left child) ; mov [eax],esi ; pop esi ; pop edi ; ret ; P: (climb while node is its parent's left) ; pop esi ; mov [eax],edx ; pop edi ; ret
// Dinkumware-shaped `_Dec` on the retail node {flag, parent, left, right, value}: the head node
// (flag 0 and parent->parent == node) steps to its right child (the maximum); a node with a left
// child goes to the rightmost node of that subtree; otherwise it climbs while it is its parent's
// left child. Returns `*this`. Every instantiation emits a byte-identical copy; this file is the
// copy at this address. One of 72 bodies of this shape.
// TU: VC7.1 emits ??F?$_Rb_tree_iterator@U?$pair@$$CBKVTSpeechGroupInfo@CombatDialogueManager@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKVTSpeechGroupInfo@CombatDialogueManager@@@std@@@2@@std@@QAEAAU01@XZ as a pick-any COMDAT in the landed row 0x008AFD00 (stdRbtree_insertunique_008afd00.cpp), whose unit
//   compiles the function from an in-class or header-inline body; no row is edited for it. Included below with no code of
//   its own (the Option S thin home, EXTRA_RULES 2026-12-19 night; the 0x004FB310 precedent). Option S: one retail compiland.
#include "../src/compiled/00/8a/stdRbtree_insertunique_008afd00.cpp"
