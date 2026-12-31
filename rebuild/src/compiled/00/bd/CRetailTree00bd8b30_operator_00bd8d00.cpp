// std::_Rb_tree<unsigned long, pair<const unsigned long, CArray<C3DVector> >, ...>::operator=(const _Rb_tree&) -- inlined clear (_M_erase @ 0x00BD8A10, head reset, size zeroed), _M_copy @ 0x00BD8B30 under the head, leftmost/rightmost walks, size copied
// Leaf: ??4?$_Rb_tree@KU?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@U?$_Select1st@U?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKV?$CArray@VC3DVector@@@@@std@@@2@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BD8D00, oracle length 178 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push ebp ; mov ebp,[other] ; push esi ; mov esi,ecx ; cmp esi,ebp ; je R ; mov eax,[esi+4] ; push ebx ; xor ebx,ebx ; cmp eax,ebx ; je S ; mov eax,[esi] ; mov ecx,[eax+4] ; push ecx ; mov ecx,esi ; call Erase ; (head re-read) mov [eax+8],eax ; mov [edx+4],ebx ; mov [eax+0Ch],eax ; mov [esi+4],ebx ; S: mov [esi+4],ebx ; mov eax,[ebp] ; mov eax,[eax+4] ; cmp eax,ebx ; jne C ; (empty source: head->parent = 0, head->left = head, head->right = head) ; ret 4 ; C: push edi ; mov edi,[esi] ; push edi ; push eax ; mov ecx,esi ; call Copy ; mov [edi+4],eax ; (leftmost walk) ; (rightmost walk) ; mov edx,[ebp+4] ; mov [esi+4],edx ; pop ebx ; R: mov eax,esi ; pop esi ; pop ebp ; ret 4
// STLport `_Rb_tree::operator=` with clear() inlined: unless
// self-assigned, a non-empty tree is erased through the recursive _M_erase @ 0x00BD8A10 and its
// head re-linked to itself (the head pointer re-read per store), the count is zeroed, and
// either the head is reset for an empty source or the source's root is cloned under the head
// (_M_copy @ 0x00BD8B30, with a named head local across the call), the leftmost/rightmost links
// re-derived and the count copied. The manifest label is propagated. One of 14 bodies.
#define FABLE_RETAIL_STLP_TREE_ASSIGN_BODY
#include "engine/C3DVector.h"
#include "engine/CArray.h"
#include "stlport/fable_map.h"

typedef std::pair<const unsigned long, CArray<C3DVector> > CBoneScalingsEntry;
typedef std::_Rb_tree<unsigned long, CBoneScalingsEntry, std::_Select1st<CBoneScalingsEntry>, std::less<unsigned long>, std::allocator<CBoneScalingsEntry> > CBoneScalingsTree;
template CBoneScalingsTree& std::_Rb_tree<unsigned long, CBoneScalingsEntry, std::_Select1st<CBoneScalingsEntry>, std::less<unsigned long>, std::allocator<CBoneScalingsEntry> >::operator=(const CBoneScalingsTree&);
