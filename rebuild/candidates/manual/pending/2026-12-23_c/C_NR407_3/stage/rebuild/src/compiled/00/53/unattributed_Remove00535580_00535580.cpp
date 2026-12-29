// Leaf: ?Remove_00535580@CRemovalTable_00535580@@QAEXPAX@Z
// CRemovalTable_00535580::Remove(key) -- erase of one node of an STLport tree: std::_Rb_global<bool>::_Rebalance_for_erase (0x0042A34E) with the header node at [this], free the returned node, drop the count
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00535580, oracle length 50 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; mov eax,[esi] ; lea ecx,[eax+0xc] ; push ecx ; lea edx,[eax+0x8] ; push edx ; add eax,0x4 ; push eax ; mov eax,[esp+14h] ; push eax ; call _Rebalance_for_erase ; add esp,10h ; test eax,eax ; je K ; push eax ; call free ; add esp,4 ; K: dec dword ptr [esi+4] ; pop esi ; ret 4
// std::_Rb_global<bool>::_Rebalance_for_erase @ 0x0042A34E (__cdecl) gets the node (`key` here) and the root,
// leftmost and rightmost pointers of the tree's header node at [this] (its fields +0x4, +0x8, +0xc);
// the node it hands back is released with free @ 0x00BFEA14,
// then the element count at +4 is decremented. One of 20 bodies of this shape.
extern "C" void __cdecl free(void* block);

struct STable {
    unsigned char _pad[0x4];
    void* m_first;                         // +0x4
    void* m_second;                        // +0x8
    void* m_third;                         // +0xc
};

#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#include "stlport/fable_map.h"   // std::_Rb_global<bool>::_Rebalance_for_erase 0x0042A34E

struct CRemovalTable_00535580 {
    STable* m_pTable;                      // +0
    long m_count;                          // +4
    void Remove_00535580(void* key);
};

void CRemovalTable_00535580::Remove_00535580(void* key)
{
    void* freed = std::_Rb_global<bool>::_Rebalance_for_erase((std::_Rb_tree_node_base*)key, (std::_Rb_tree_node_base*&)m_pTable->m_first, (std::_Rb_tree_node_base*&)m_pTable->m_second, (std::_Rb_tree_node_base*&)m_pTable->m_third);
    if (freed)
        free(freed);
    --m_count;
}