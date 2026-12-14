// CRetailTree_00516f80::operator=(const CRetailTree_00516f80&) -- inlined clear (Erase @ 0x005149B0, head reset, size zeroed), Copy @ 0x00516F80 under the head, leftmost/rightmost walks, size copied
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00517370, oracle length 178 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push ebp ; mov ebp,[other] ; push esi ; mov esi,ecx ; cmp esi,ebp ; je R ; mov eax,[esi+4] ; push ebx ; xor ebx,ebx ; cmp eax,ebx ; je S ; mov eax,[esi] ; mov ecx,[eax+4] ; push ecx ; mov ecx,esi ; call Erase ; (head re-read) mov [eax+8],eax ; mov [edx+4],ebx ; mov [eax+0Ch],eax ; mov [esi+4],ebx ; S: mov [esi+4],ebx ; mov eax,[ebp] ; mov eax,[eax+4] ; cmp eax,ebx ; jne C ; (empty source: head->parent = 0, head->left = head, head->right = head) ; ret 4 ; C: push edi ; mov edi,[esi] ; push edi ; push eax ; mov ecx,esi ; call Copy ; mov [edi+4],eax ; (leftmost walk) ; (rightmost walk) ; mov edx,[ebp+4] ; mov [esi+4],edx ; pop ebx ; R: mov eax,esi ; pop esi ; pop ebp ; ret 4
// VC6-era Dinkumware `_Tree::operator=` with `erase(begin(), end())` inlined: unless
// self-assigned, a non-empty tree is erased through the recursive Erase @ 0x005149B0 and its
// head re-linked to itself (the head pointer re-read per store), the count is zeroed, and
// either the head is reset for an empty source or the source's root is cloned under the head
// (Copy @ 0x00516F80, with a named head local across the call), the leftmost/rightmost links
// re-derived and the count copied. The manifest label is propagated. One of 14 bodies.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00517370 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??4?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VC2DVector@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@VC2DVector@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@VC2DVector@@@std@@@3@@std@@QAEAAV01@ABV01@@Z
#define FABLE_RETAIL_STLP_TREE_ASSIGN_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_string.h"
#include "engine/C2DVector.h"
#include "stlport/fable_map.h"
typedef std::pair<const CCharString,C2DVector> RegionExitOffset;
typedef std::_Rb_tree<CCharString,RegionExitOffset,std::_Select1st<RegionExitOffset>,std::less<CCharString>,std::allocator<RegionExitOffset> > RegionExitTree;
template RegionExitTree& RegionExitTree::operator=(const RegionExitTree&);
