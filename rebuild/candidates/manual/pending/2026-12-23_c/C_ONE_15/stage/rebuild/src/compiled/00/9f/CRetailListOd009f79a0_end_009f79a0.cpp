// CRetailListOd_009f79a0::end() -- end() of a retail (VC6-era Dinkumware) std::list in an unoptimised translation unit: the iterator built from the sentinel head node
// Leaf: ?end@CRetailListOd_009f79a0@@QAE?AUiterator@1@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F79A0, length 38 bytes (+ int3 padding; the 48-byte catalog row includes 10 of it), `ret 4`.
// Label: the catalog name "CPersistTraits<CReactionFrequencyTraitsArray>::~CPersistTraits" is propagated; the body is
//   the list end() of the landed unoptimised list family next to it (begin() 0x009F7910 / 0x009F7940, the dtors
//   0x009F7AA0 / 0x009F7CE0). Its twin 0x009F7970 is byte-identical (another instantiation).
// Callees: the list iterator's constructor from a node pointer @ 0x0041C780 (`mov eax,ecx ; mov [eax],arg ; ret 4`).
// Pragma: #pragma optimize("", off) -- `this` homed at [ebp-8] and reloaded, the head node homed at [ebp-4] (a named
//   local), the iterator built in the hidden result pointer ([ebp+8]) and that pointer returned in eax.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VSYNC_LIST                         // the iterator base only declares its constructor 0x0041C780 and _M_decr 0x0041C7B0
#include "stlport/fable_containers.h"
#pragma optimize("", off)
struct CRetailListOd_009f79a0 {
    typedef std::_List_node_base SNode;
    struct iterator : std::_List_iterator_base {
        iterator(SNode* node) : std::_List_iterator_base(node) { }
    };
    SNode* m_pHead;                                          // +0x00 sentinel node
    iterator end();
};

CRetailListOd_009f79a0::iterator CRetailListOd_009f79a0::end()
{
    SNode* head = m_pHead;
    return iterator(head);
}
