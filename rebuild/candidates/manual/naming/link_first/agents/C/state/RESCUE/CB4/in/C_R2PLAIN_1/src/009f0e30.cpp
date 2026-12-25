// CRetailTree_009f0e30::Erase(SNode*) -- unlink through std::_Rb_global<bool>::_Rebalance_for_erase 0x0042A34E (node, &head->parent, &head->left, &head->right), destroy the CCharString value at +0x10, free the node, return the decremented size
// Leaf: ?Erase_CRetailTree_009f0e30@CRetailTree_009f0e30@@QAEKPAUSNode@1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F0E30, oracle length 66 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; mov eax,[esi] ; push edi ; lea ecx,[eax+0Ch] ; push ecx ; lea edx,[eax+8] ; push edx ; add eax,4 ; push eax ; mov eax,[where] ; push eax ; call Unlink ; mov edi,eax ; add esp,10h ; lea ecx,[edi+0x10] ; call CCharString::~CCharString ; test edi,edi ; je F ; push edi ; call free ; add esp,4 ; F: mov eax,[esi+4] ; dec eax ; mov [esi+4],eax ; pop edi ; pop esi ; ret 4
// STLport tree erase: std::_Rb_global<bool>::_Rebalance_for_erase 0x0042A34E takes the node and the
// addresses of the head's parent/left/right links (formed in place with `add eax,4` for the
// last) and returns the unlinked node, whose CCharString value at +0x10 is destroyed
// (@ 0x0099EAE0) before the node is freed through the null-tested deallocate (free @
// 0x00BFEA14); the size is decremented and returned (`mov/dec/mov` form). The manifest label
// is propagated; the tree is named descriptively. One of 13 bodies of this shape.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY   // _Rb_global<bool>::_Rebalance_for_erase 0x0042A34E, declared only
#include "stlport/fable_map.h"
#include "fable_string.h"
extern "C" void __cdecl free(void* block);

struct CRetailTree_009f0e30 {
    struct SNode : std::_Rb_tree_node_base {
        CCharString value;                      // +0x10
    };
    SNode* head;                           // +0
    unsigned long size;                    // +4
    unsigned long Erase_CRetailTree_009f0e30(SNode* where);
};


unsigned long CRetailTree_009f0e30::Erase_CRetailTree_009f0e30(SNode* where)
{
    SNode* victim = static_cast<SNode*>(std::_Rb_global<bool>::_Rebalance_for_erase(where, head->_M_parent, head->_M_left, head->_M_right));
    victim->value.~CCharString();
    if (victim)
        free(victim);
    return --size;
}
