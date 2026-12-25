// CGraphicBankManager::~CGraphicBankManager() -- releases every bank entry's counted bank pointer, then destroys the entry list and the CBase base
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F86C0, length 111 bytes.
// Callees: the count block's per-type destroy function (__fastcall, object in ecx), operator delete @ 0x00BFE9BC (the
//          count block), the entry list's clear @ 0x009F89B0 (manifest "remove_if<...>", propagated: it walks the nodes
//          destroying the entry's string +0x34 and counted pointer +0x38), free @ 0x00BFEA14 (the sentinel node),
//          CBaseClassNonCopyable::~CBaseClassNonCopyable @ 0x0099A300 (tail jump).
// Vtable: CGraphicBankManager 0x0129C7E4.
// Shape: the destructor body walks the STLport list (sentinel at +4) and resets each entry's counted pointer through an
// inline Reset (release, then count block and object zeroed from the shared `xor ebx,ebx`); the list member's
// destructor is the out-of-line clear plus a null-tested free of the sentinel; the base destructor is tail-jumped.
// Model: local (entry layout from the clear routine; the leading entry words are opaque).
// Leaf: ??1CGraphicBankManager
void operator delete(void* p);                     // 0x00BFE9BC
extern "C" void free(void* p);                     // 0x00BFEA14
struct SCountBlock {
    long m_references;                             // +0
    void (__fastcall* m_pfnDestroy)(void*);        // +4
    void* m_pObject;                               // +8
};
struct CGraphicBank;
template <class T> class CCountedPointer { public:
    T*           Data;                             // +0
    SCountBlock* Info;                             // +4
    void Reset()
    {
        if (Info) {
            --Info->m_references;
            if (Info->m_references == 0) {
                Info->m_pfnDestroy(Info->m_pObject);
                delete Info;
            }
        }
        Info = 0;
        Data = 0;
    }
};
class CCharString { public:
    void* m_pData;
};

namespace std {
template <class T> struct _List_node {
    _List_node* _M_next;
    _List_node* _M_prev;
    T _M_data;                                     // +0x08
};
template <class T> class allocator;
template <class T, class A> class _List_base { public:
    _List_node<T>* _M_node;
    void clear();                                  // 0x009F89B0
    ~_List_base()
    {
        clear();
        if (_M_node)
            free(_M_node);
    }
};
template <class T, class A = allocator<T> > class list : public _List_base<T, A> { };
}
class CBaseClassNonCopyable {
protected:
    virtual ~CBaseClassNonCopyable();                              // 0x0099A300
};
class CGraphicBankManager : public CBaseClassNonCopyable { public:
    class CGraphicDataBankInfo { public:            // 0x38 bytes, Ego_r.pdb
        unsigned char _pad00[0x2c];
        CCharString m_name;                         // +0x2c
        CCountedPointer<CGraphicBank> m_pBank;      // +0x30
    };
    std::list<CGraphicDataBankInfo> m_banks;                                  // +0x04
    virtual ~CGraphicBankManager();
};

CGraphicBankManager::~CGraphicBankManager()
{
    for (std::_List_node<CGraphicDataBankInfo>* node = m_banks._M_node->_M_next; node != m_banks._M_node; node = node->_M_next)
        node->_M_data.m_pBank.Reset();
}
