// Leaf: ??F?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@P6IPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@P6IPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z@std@@@2@@std@@QAEAAU01@XZ
// Name fix (PB1, kit PB1_TINST_2): self respelt from ?Decrement@CRetailTreeIterator@@QAEAAU1@XZ to ??F?$_Rb_tree_iterator@U?$pair@$$
//   CBVCCharString@@P6IPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@P6IPAVCCo
//   mbatSequenceBase@@AAVCThingCreatureBase@@0@Z@std@@@2@@std@@QAEAAU01@XZ, the STLport 4.6.2 member spelling over the element type
//   the caller fixes (no PDB set names it at this address; descriptive_names line), which the landed caller(s) already bind (wrong
//   binding). The body is the shared STLport header's, emitted by an explicit instantiation (grade MATCH at HEAD probe); the row-local
//   model is retired.
// CRetailTreeIterator::Decrement() -- red-black tree iterator operator--: predecessor node
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006F00F0, oracle length 79 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  mov eax,ecx ; push edi ; mov edi,[eax] ; cmp byte ptr [edi],0 ; jne L ; mov ecx,[edi+4] ; cmp [ecx+4],edi ; jne L ; mov edi,[edi+0Ch] ; mov [eax],edi ; pop edi ; ret ; L: push esi ; mov esi,[edi+8] ; test esi,esi ; je P ; (descend right from the left child) ; mov [eax],esi ; pop esi ; pop edi ; ret ; P: (climb while node is its parent's left) ; pop esi ; mov [eax],edx ; pop edi ; ret
// Dinkumware-shaped `_Dec` on the retail node {flag, parent, left, right, value}: the head node
// (flag 0 and parent->parent == node) steps to its right child (the maximum); a node with a left
// child goes to the rightmost node of that subtree; otherwise it climbs while it is its parent's
// left child. Returns `*this`. Every instantiation emits a byte-identical copy; this file is the
// copy at this address. One of 72 bodies of this shape.
#define FABLE_RETAIL_COMBAT_SEQUENCE_SELECTION_PASS27
#include "engine/CCombatSequenceBase.h"
#include "fable_compiler.h"
#include <stdlib.h>
#include "engine/CThingCreatureBase.h"
#include "engine/CCombatTypeDef.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"

// Explicit instantiation of the shared-header template: emits the pick-any COMDAT retail 0x006F00F0 is.
template std::_Rb_tree_iterator<std::pair<CCharString const, CCombatSequenceBase* ( __fastcall*)(CThingCreatureBase&, CThingCreatureBase&)>, std::_Nonconst_traits<std::pair<CCharString const, CCombatSequenceBase* (__fastcall*)(CThingCreatureBase&, CThingCreatureBase&)> > >& std::_Rb_tree_iterator<std::pair<CCharString const, CCombatSequenceBase* (__fastcall*)(CThingCreatureBase&, CThingCreatureBase&)>, std::_Nonconst_traits<std::pair<CCharString const, CCombatSequenceBase* (__fastcall*)(CThingCreatureBase&, CThingCreatureBase&)> > >::operator--();
