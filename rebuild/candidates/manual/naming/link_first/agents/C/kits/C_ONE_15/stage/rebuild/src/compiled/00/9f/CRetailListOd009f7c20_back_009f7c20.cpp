// CRetailListOd_009f7c20::back() -- back() of a retail (VC6-era Dinkumware) std::list in an unoptimised translation unit: step an end() iterator back once and return the last element
// Leaf: ?back@CRetailListOd_009f7c20@@QAEAAJXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F7C20, length 47 bytes (+ one int3; the 48-byte catalog row includes it), plain `ret`.
// Label: the catalog name "CPersistTraits<CObjectFamilyEntry>::TransferBinaryOut" is propagated; the body belongs to
//   the landed unoptimised list family around it (begin() 0x009F7910, dtors 0x009F7AA0 / 0x009F7CE0). No callers.
// Callees: std::_List_iterator_base's constructor from a node pointer 0x0041C780, its _M_decr 0x0041C7B0
//   (`_M_node = _M_node->_M_prev`).
// Pragma: #pragma optimize("", off) -- `this` homed at [ebp-0Ch], the head node at [ebp-8] (a named local), the
//   iterator at [ebp-4]; the element (node +8) is addressed inline from the iterator's node.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VSYNC_LIST                         // the iterator base only declares its constructor 0x0041C780 and _M_decr 0x0041C7B0
#include "stlport/fable_containers.h"
#pragma optimize("", off)
struct CRetailListOd_009f7c20 {
    struct SNode : std::_List_node_base {
        long   m_value;                                      // +0x08
    };
    SNode* m_pHead;                                          // +0x00 sentinel node
    long& back();
};

long& CRetailListOd_009f7c20::back()
{
    SNode* head = m_pHead;
    std::_List_iterator_base last(head);
    last._M_decr();
    return ((SNode*)last._M_node)->m_value;
}