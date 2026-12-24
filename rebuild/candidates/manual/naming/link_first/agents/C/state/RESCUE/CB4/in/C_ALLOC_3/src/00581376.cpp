// std::copy(list<CHeroMarriageInfo>::iterator first, last, back_insert_iterator<vector<CHeroMarriageInfo> > result) -- STLport 4.6 _algobase.h
// Leaf: ??$copy@U?$_List_iterator@VCHeroMarriageInfo@@U?$_Nonconst_traits@VCHeroMarriageInfo@@@std@@@std@@V?$back_insert_iterator@V?$vector@VCHeroMarriageInfo@@V?$allocator@VCHeroMarriageInfo@@@std@@@std@@@2@@std@@YI?AV?$back_insert_iterator@V?$vector@VCHeroMarriageInfo@@V?$allocator@VCHeroMarriageInfo@@@std@@@std@@@0@U?$_List_iterator@VCHeroMarriageInfo@@U?$_Nonconst_traits@VCHeroMarriageInfo@@@std@@@0@0V10@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00581376, 42 bytes, `ret 0Ch`; `__fastcall`, hidden result pointer in ecx. Callee: __copy_aux 0x0058123A with the
//   __false_type temporary. Only caller: CTCHeroStats::OnSerialise 0x0057E2F1 (`std::copy(Marriages.begin(), Marriages.end(),
//   std::back_inserter(marriages_vector))`), which emits the same function under this name.
// Model: as in 0x0058123A (CHeroMarriageInfo: 24 bytes, Ego_r.pdb members; its copy constructor is out of line).
#pragma optimize("y", off)
#pragma optimize("s", on)
#include <stddef.h>

class CHeroMarriageInfo { public:                          // 0x18 bytes (Ego_r.pdb)
    unsigned __int64 WifeUID;                       // +0x00
    unsigned __int64 MaritalHomeUID;                // +0x08
    long             State;                         // +0x10 EMarriageState
    bool             GayMarriage;                   // +0x14
    CHeroMarriageInfo(const CHeroMarriageInfo& other);   // 0x0057A3A2
};

namespace std {

struct __false_type { __false_type() { } };

struct _List_node_base { _List_node_base* _M_next; _List_node_base* _M_prev; };

template <class _Tp> struct _Nonconst_traits;
template <class _Tp, class _Traits> struct _List_iterator {
    _List_node_base* _M_node;
    _List_iterator(_List_node_base* __x) : _M_node(__x) {}
    _List_iterator(const _List_iterator& __x) : _M_node(__x._M_node) {}
};

template <class _Tp> class allocator;
template <class _Tp, class _Alloc = allocator<_Tp> > class vector {
public:
    _Tp* _M_start;
    _Tp* _M_finish;
    _Tp* _M_end_of_storage;
    void push_back(const _Tp& __x);                 // 0x00580500
};

template <class _Container> class back_insert_iterator {
protected:
    _Container* container;
public:
    explicit back_insert_iterator(_Container& __x) : container(&__x) {}
};

typedef _List_iterator<CHeroMarriageInfo, _Nonconst_traits<CHeroMarriageInfo> >                 CMarriageListIter;
typedef back_insert_iterator<vector<CHeroMarriageInfo> >  CMarriageVectorInserter;

template <class _InputIter, class _OutputIter>
_OutputIter __fastcall __copy_aux(_InputIter __first, _InputIter __last, _OutputIter __result, const __false_type&);   // 0x0058123A

template <class _InputIter, class _OutputIter>
_OutputIter __fastcall copy(_InputIter __first, _InputIter __last, _OutputIter __result)
{
    return __copy_aux(__first, __last, __result, __false_type());
}

template CMarriageVectorInserter __fastcall copy(CMarriageListIter, CMarriageListIter, CMarriageVectorInserter);

}
