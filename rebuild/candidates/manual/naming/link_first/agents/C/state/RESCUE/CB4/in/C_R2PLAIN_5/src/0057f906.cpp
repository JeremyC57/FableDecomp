// std::__distance of _Rb_tree_iterator<pair<void* const, float>> -- counts the __cdecl successor steps @ 0x004292C0 from first to last (size TU)
// Leaf: ??$__distance@U?$_Rb_tree_iterator@U?$pair@QAXM@std@@U?$_Nonconst_traits@U?$pair@QAXM@std@@@2@@std@@@std@@YAHABU?$_Rb_tree_iterator@U?$pair@QAXM@std@@U?$_Nonconst_traits@U?$pair@QAXM@std@@@2@@0@0ABUinput_iterator_tag@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057F906, oracle length 35 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  mov eax,[first] ; mov ecx,[last] ; mov eax,[eax] ; push esi ; mov esi,[ecx] ; push edi ; xor edi,edi ; jmp T ; L: push eax ; call 0x004292C0 ; pop ecx ; inc edi ; T: cmp eax,esi ; jne L ; mov eax,edi ; pop edi ; pop esi ; ret
// Bidirectional-iterator distance for a tree: both iterators' nodes are loaded first, the end
// node cached, and the loop advances through the __cdecl successor helper @ 0x004292C0, counting
// after each step; the size TU cleans the argument with `pop ecx`.
// Body: the shared STLport template, explicit instantiation (form of the landed row 0x0042A8BD of the same function)
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#include "stlport/fable_map.h"
#pragma optimize("s", on)
template int __cdecl std::__distance<std::_Rb_tree_iterator<std::pair<void *const, float>, std::_Nonconst_traits<std::pair<void *const, float> > > >(std::_Rb_tree_iterator<std::pair<void *const, float>, std::_Nonconst_traits<std::pair<void *const, float> > > const&, std::_Rb_tree_iterator<std::pair<void *const, float>, std::_Nonconst_traits<std::pair<void *const, float> > > const&, std::input_iterator_tag const&);
