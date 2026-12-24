// CRemovalTable_0082efe0::Remove(key) -- std::_Rb_global<bool>::_Rebalance_for_erase 0x0042A34E over the table at [this]+0x4/0x8/0xc, free the returned block, drop the count
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0082EFE0, oracle length 50 bytes.
// Leaf: ?Remove_0082efe0@CRemovalTable_0082efe0@@QAEXPAX@Z
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; mov eax,[esi] ; lea ecx,[eax+0xc] ; push ecx ; lea edx,[eax+0x8] ; push edx ; add eax,0x4 ; push eax ; mov eax,[esp+14h] ; push eax ; call Helper ; add esp,10h ; test eax,eax ; je K ; push eax ; call free ; add esp,4 ; K: dec dword ptr [esi+4] ; pop esi ; ret 4
// Container removal: std::_Rb_global<bool>::_Rebalance_for_erase 0x0042A34E gets the key and the addresses of three
// consecutive fields of the table object at [this]; whatever block it hands back is released with free @ 0x00BFEA14,
// then the element count at +4 is decremented. One of 20 bodies of this shape.
extern "C" void __cdecl free(void* block);

#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY   // _Rb_global<bool>::_Rebalance_for_erase 0x0042A34E, declared only
#include "stlport/fable_map.h"

struct CRemovalTable_0082efe0 {
    std::_Rb_tree_node_base* m_pTable;  // +0, the header node
    long m_count;                          // +4
    void Remove_0082efe0(void* key);
};

void CRemovalTable_0082efe0::Remove_0082efe0(void* key)
{
    void* freed = std::_Rb_global<bool>::_Rebalance_for_erase(static_cast<std::_Rb_tree_node_base*>(key), m_pTable->_M_parent, m_pTable->_M_left, m_pTable->_M_right);
    if (freed)
        free(freed);
    --m_count;
}
