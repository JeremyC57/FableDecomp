// CRetailListOd_009f7940::begin() -- begin() of a retail (VC6-era Dinkumware) std::list in an unoptimised translation unit: the iterator built from the sentinel's next node
// Leaf: ?begin@CRetailListOd_009f7940@@QAE?AUiterator@1@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F7940, length 41 bytes.
// Label: the catalog name "CTCVillage::GetBestTaskForThing<CVillageTaskCarryCrate>" is propagated; the body is the
// list begin() of the landed unoptimised list family (CRetailListOd_009f7aa0 / _009f7ce0 next to it) and has no
// callers or vtable references. It is byte-identical to its twin 0x009F7910 (another instantiation).
// Callees: the list iterator's constructor from a node pointer @ 0x0041C780 (`mov eax,ecx ; mov [eax],arg ; ret 4`).
// Pragma: #pragma optimize("", off) -- `this` homed at [ebp-8] and reloaded, the first node homed at [ebp-4] (a named
// local), the iterator returned through the hidden result pointer ([ebp+8]) and that pointer returned in eax.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VSYNC_LIST                         // the iterator base only declares its constructor 0x0041C780 and _M_decr 0x0041C7B0
#include "stlport/fable_containers.h"
#pragma optimize("", off)
struct CRetailListOd_009f7940 {
    typedef std::_List_node_base SNode;
    struct iterator : std::_List_iterator_base {
        iterator(SNode* node) : std::_List_iterator_base(node) { }
    };
    SNode* m_pHead;                                          // +0x00 sentinel node
    iterator begin();
};

CRetailListOd_009f7940::iterator CRetailListOd_009f7940::begin()
{
    SNode* first = m_pHead->_M_next;
    return iterator(first);
}
