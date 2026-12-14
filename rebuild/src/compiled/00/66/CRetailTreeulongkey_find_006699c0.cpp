// CRetailTree_ulongkey::find(const unsigned long&) -- lower-bound walk, then end() unless the key matches
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006699C0, oracle length 71 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  mov ecx,[ecx] ; mov eax,[ecx+4] ; test eax,eax ; push esi ; push edi ; mov edi,[esp+10h] ; mov edx,ecx ; je E ; mov esi,[edi] ; L: cmp [eax+10h],esi ; jb R ; mov edx,eax ; mov eax,[eax+8] ; jmp T ; R: mov eax,[eax+0Ch] ; T: test eax,eax ; jne L ; E: cmp edx,ecx ; je H ; mov eax,[edi] ; cmp eax,[edx+10h] ; jae F ; H: (result = head) ; ret 8 ; F: (result = node) ; ret 8
// std::map/set::find on the retail tree with an unsigned 32-bit key at +0x10: lower_bound descends
// from head->parent (right when node->key < key, else remember the node and go left), then the
// result is end() (the head) when nothing was found or key < found->key. The iterator is returned
// through the hidden pointer (`ret 8`: result pointer + key reference). One of 12 bodies.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/007a76f0/respell/006699c0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ?find@?$_Rb_tree@KU?$pair@$$CBKJ@std@@U?$_Select1st@U?$pair@$$CBKJ@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKJ@std@@@2@@std@@QBE?AU?$_Rb_tree_iterator@U?$pair@$$CBKJ@std@@U?$_Const_traits@U?$pair@$$CBKJ@std@@@2@@2@ABK@Z
#define FABLE_RETAIL_STLP_ULONG_LONG_MFIND_SIZE_PASS28
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_NOINLINE
#include "stlport/fable_map.h"

typedef std::pair<const unsigned long,long> EffectValue;
typedef std::_Rb_tree<unsigned long,EffectValue,std::_Select1st<EffectValue>,
    std::less<unsigned long>,std::allocator<EffectValue> > EffectTree;

template EffectTree::const_iterator EffectTree::find(const unsigned long&) const;
