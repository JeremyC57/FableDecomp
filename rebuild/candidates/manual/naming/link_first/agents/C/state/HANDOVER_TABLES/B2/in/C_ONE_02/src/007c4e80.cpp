// public: void __thiscall std::_List_base<CIntelligentPointer<CThingCreatureBase>, std::allocator<CIntelligentPointer<CThingCreatureBase>>>::clear(void)
// Leaf: ?clear@?$_List_base@V?$CIntelligentPointer@VCThingCreatureBase@@@@V?$allocator@V?$CIntelligentPointer@VCThingCreatureBase@@@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007C4E80, oracle length 58 bytes.
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
namespace std { template <class T0> class allocator; }
template <class T0> class CIntelligentPointer;
class CThingCreatureBase;
extern "C" void __cdecl free(void* block);

struct CNodeValue_007c4e80 {
    virtual ~CNodeValue_007c4e80();                     // slot 0: scalar deleting destructor
};

// Scaffolding: the row's container model, spelled as the instance that Fable.exe calls.
namespace std {
template <class T, class A> class _List_base { public:
    struct SNode {
        SNode* m_next;                     // +0
        SNode* m_prev;                     // +4
        CNodeValue_007c4e80 m_value;                    // +0x8
    };
    SNode* m_head;                         // +0 sentinel
    void clear();
};
}

template <class T, class A> void std::_List_base<T, A>::clear()
{
    SNode* cur = m_head->m_next;
    while (cur != m_head) {
        SNode* tmp = cur;
        cur = cur->m_next;
        tmp->m_value.~CNodeValue_007c4e80();
        free(tmp);
    }
    m_head->m_next = m_head;
    m_head->m_prev = m_head;
}
template void std::_List_base<CIntelligentPointer<CThingCreatureBase>, std::allocator<CIntelligentPointer<CThingCreatureBase> > >::clear();
