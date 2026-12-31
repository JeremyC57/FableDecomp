// Leaf: ??$find@K@?$_Rb_tree@KU?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@U?$_Select1st@U?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@@2@@1@ABK@Z
// CRetailTree_ulongkey::find(const unsigned long&) -- lower-bound walk, then end() unless the key matches
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B83520, oracle length 71 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  mov ecx,[ecx] ; mov eax,[ecx+4] ; test eax,eax ; push esi ; push edi ; mov edi,[esp+10h] ; mov edx,ecx ; je E ; mov esi,[edi] ; L: cmp [eax+10h],esi ; jb R ; mov edx,eax ; mov eax,[eax+8] ; jmp T ; R: mov eax,[eax+0Ch] ; T: test eax,eax ; jne L ; E: cmp edx,ecx ; je H ; mov eax,[edi] ; cmp eax,[edx+10h] ; jae F ; H: (result = head) ; ret 8 ; F: (result = node) ; ret 8
// std::map/set::find on the retail tree with an unsigned 32-bit key at +0x10: lower_bound descends
// from head->parent (right when node->key < key, else remember the node and go left), then the
// result is end() (the head) when nothing was found or key < found->key. The iterator is returned
// through the hidden pointer (`ret 8`: result pointer + key reference). One of 14 bodies.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00b83520 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE
#include "engine/C3DVector.h"
#include "engine/CArray.h"
#include "stlport/fable_map.h"

typedef std::pair<const unsigned long, CArray<C3DVector> > BoneEntry;
typedef std::_Rb_tree<unsigned long, BoneEntry, std::_Select1st<BoneEntry>,
                     std::less<unsigned long>, std::allocator<BoneEntry> > BoneTree;

template BoneTree::iterator BoneTree::find<unsigned long>(const unsigned long&);
