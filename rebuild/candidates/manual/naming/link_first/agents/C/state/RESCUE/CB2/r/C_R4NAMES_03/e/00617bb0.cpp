// public: void __thiscall CThingSearchTools::GetAllThings<CThingCreatureBase, std::list<CThingCreatureBase const *, std::allocator<CThingCreatureBase const *>>, CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InMap>>(CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InMap> const &, std::list<CThingCreatur
// Leaf: ??$GetAllThings@VCThingCreatureBase@@V?$list@PBVCThingCreatureBase@@V?$allocator@PBVCThingCreatureBase@@@std@@@std@@V?$CFilter_Bind2@VCThingFilter_HasTC@@VCThingFilter_InMap@@@@@CThingSearchTools@@QBEXABV?$CFilter_Bind2@VCThingFilter_HasTC@@VCThingFilter_InMap@@@@AAV?$list@PBVCThingCreatureBase@@V?$allocator@PBVCThingCreatureBase@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00617BB0, 155 bytes (`ret 8`).
// Name: as in the PDB name sets; the class is the one of the shared header.
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGS_DECL
#include "fable_compiler.h"
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_PEEKCLASSLIST
#include "engine/CThingSearchTools.h"
#include <stdlib.h>

inline void* operator new(unsigned int, void* where) { return where; }
struct __true_type { __true_type() {} };

// ---- CThing (retail layout; Ego_r.pdb offsets in brackets) -------------------------------------
// Retail CThing sits 0x10 below the PDB from ThingTypeFlags on: UsingComponents +0x20 [PDB +0x20],
// ThingTypeFlags +0x6c [PDB +0x7c], the state bit byte +0x91 [PDB +0xa1] = Dead 0x01,
// IncludeInThingScans 0x04, Activated 0x08, InLimbo 0x20.
class CThing { public:
    enum { ThingTypeMask = 0 };                       // every thing matches the CThing type mask
    unsigned char _pad_0x00[0x20];
    unsigned char UsingComponents[0x24];              // +0x20 bitset<274> of present thing components
    unsigned char _pad_0x44[0x6c - 0x44];
    unsigned long ThingTypeFlags;                     // +0x6c THING_TYPE_* inheritance bits
    unsigned char _pad_0x70[0x91 - 0x70];
    unsigned char StateBits;                          // +0x91 Dead / IncludeInThingScans / Activated / InLimbo

    // CThing::IsIncludedInThingScans (out of line at 0x0048BC40), inlined here.
    bool IsIncludedInThingScans() const
    {
        unsigned char f = StateBits;
        unsigned char nf = ~f;
        if ((f & 0x04) && (f & 0x08) && (nf & 0x01) && !(f & 0x20))
            return true;
        return false;
    }
};

// The type test: the mask is copied into a local first, so the CThing (mask 0) test folds late and
// keeps retail's `xor dl,dl ; jne`, and a byte-sized mask compares through the low byte.
template <class T> inline bool IsThingOfType(const CThing* thing)
{
    unsigned long mask = T::ThingTypeMask;
    return (thing->ThingTypeFlags & mask) == mask;
}

// The thing as the searched type, returned by value (a fresh temporary for push_back's const T&).
template <class T> inline T* ThingCast(CThing* thing) { return (T*)thing; }

// The thing manager's lists: std::list<CThing*> (STLport: the node pointer at +0, node = next, prev, value).
struct CThingList {
    struct SNode { SNode* m_pNext; SNode* m_pPrev; CThing* m_value; };
    SNode* m_pHead;
    struct iterator {
        SNode* m_pNode;
        iterator(SNode* node) : m_pNode(node) {}
        CThing* operator*() const { return m_pNode->m_value; }
        iterator& operator++() { m_pNode = m_pNode->m_pNext; return *this; }
        bool operator!=(const iterator& o) const { return m_pNode != o.m_pNode; }
    };
    iterator begin() { return iterator(m_pHead->m_pNext); }
    iterator end() { return iterator(m_pHead); }
};

// The result: STLport list<T*>; push_back is insert(end(), x), the node comes from the CRT malloc 0x00BFEA0E.
namespace std {
template <class T> class allocator;
template <class T, class A = allocator<T> > class list {
public:
    struct SNode { SNode* _M_next; SNode* _M_prev; T _M_data; };
    struct iterator {
        SNode* _M_node;
        iterator(SNode* node) : _M_node(node) {}
        iterator(const iterator& o) : _M_node(o._M_node) {}
    };
    SNode* _M_node;
    iterator end() { return iterator(_M_node); }
    SNode* _M_create_node(const T& x)
    {
        SNode* p = (SNode*)malloc(sizeof(SNode));
        new (&p->_M_data) T(x);
        return p;
    }
    iterator insert(iterator position, const T& x)
    {
        SNode* tmp = _M_create_node(x);
        SNode* n = position._M_node;
        SNode* prev = n->_M_prev;
        tmp->_M_next = n;
        tmp->_M_prev = prev;
        prev->_M_next = tmp;
        n->_M_prev = tmp;
        return iterator(tmp);
    }
    void push_back(const T& x) { insert(end(), x); }
};
}

class CThingCreatureBase : public CThing { public: enum { ThingTypeMask = 0xf }; };
class CThingFilter_HasTC { public:
    long Type;                                       // ETCInterfaceType
    bool operator()(const CThing& thing) const;       // 0x006A80A0
};
class CThingFilter_InMap { public:
    long MapNumber;
    bool operator()(const CThing& thing) const;       // 0x006A7930
};
template <class A, class B> class CFilter_Bind2 { public:     // both filters, held by reference
    const A& First;
    const B& Second;
    template <class T> bool operator()(const T& thing) const { return First(thing) && Second(thing); }
};
template <class A, class B, class C> class CFilter_Bind3 { public:
    const A& First;
    const B& Second;
    const C& Third;
    template <class T> bool operator()(const T& thing) const { return First(thing) && Second(thing) && Third(thing); }
};
template <class A, class B, class C, class D, class E> class CFilter_Bind5 { public:
    const A& First;
    const B& Second;
    const C& Third;
    const D& Fourth;
    const E& Fifth;
    template <class T> FABLE_FORCEINLINE bool operator()(const T& thing) const
    { return First(thing) && Second(thing) && Third(thing) && Fourth(thing) && Fifth(thing); }
};
template <class A> class CFilter_Not { public:               // the negated filter, held by reference
    const A& Filter;
    template <class T> bool operator()(const T& thing) const { return !Filter(thing); }
};


// Every scan-visible thing of the whole thing list that is of type TThing and passes the filter.
template <class TThing, class TContainer, class TFilter>
void CThingSearchTools::GetAllThings(const TFilter& filter, TContainer& result) const
{
    CThingList* things = const_cast<CThingList*>(reinterpret_cast<const CThingList*>(&PeekClassList()));
    for (CThingList::iterator it = things->begin(); it != things->end(); ++it)
    {
        CThing* thing = *it;
        if (thing->IsIncludedInThingScans() && IsThingOfType<TThing>(thing) && filter(*(TThing*)thing))
            result.push_back((TThing*)thing);
    }
}

template void CThingSearchTools::GetAllThings<CThingCreatureBase, std::list<const CThingCreatureBase*>, CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InMap> >(const CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InMap>&, std::list<const CThingCreatureBase*>&) const;
