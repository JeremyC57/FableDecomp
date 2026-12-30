// std::back_insert_iterator<std::vector<CHeroMarriageInfo, std::allocator<CHeroMarriageInfo>>> std::copy<std::_List_iterator<CHeroMarriageInfo, std::_Nonconst_traits<CHeroMarriageInfo>>, std::back_insert_iterator<std::vector<CHeroMarriageInfo, std::allocator<CHeroMarriageInfo>>>>(std::_List_iterator<C
// Leaf: ??$copy@U?$_List_iterator@VCHeroMarriageInfo@@U?$_Nonconst_traits@VCHeroMarriageInfo@@@std@@@std@@V?$back_insert_iterator@V?$vector@VCHeroMarriageInfo@@V?$allocator@VCHeroMarriageInfo@@@std@@@std@@@2@@std@@YI?AV?$back_insert_iterator@V?$vector@VCHeroMarriageInfo@@V?$allocator@VCHeroMarriageInfo@@@std@@@std@@@0@U?$_List_iterator@VCHeroMarriageInfo@@U?$_Nonconst_traits@VCHeroMarriageInfo@@@std@@@0@0V10@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00581376.
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
#pragma optimize("s", on)
#pragma optimize("y", off)
class CHeroMarriageInfo;
namespace std {
struct __false_type { __false_type() { } };
struct _List_node_base { _List_node_base* _M_next; _List_node_base* _M_prev; };
template <class T> struct _Nonconst_traits;
struct _List_iterator_base { _List_node_base* _M_node; };
template <class T, class Traits> struct _List_iterator : public _List_iterator_base {
    typedef _List_iterator<T, _Nonconst_traits<T> > iterator;
    _List_iterator() { }
    _List_iterator(const iterator& x) { _M_node = x._M_node; }
};
template <class T> class allocator;
template <class T, class A = allocator<T> > class vector;
template <class C> class back_insert_iterator { protected: C* container; public: back_insert_iterator& operator=(const back_insert_iterator& o) { container = o.container; return *this; } };
template <class I, class O> O __fastcall __copy_aux(I first, I last, O result, const __false_type&);   // 0x0058123A
template <class I, class O> O __fastcall copy(I first, I last, O result) { return __copy_aux(first, last, result, __false_type()); }
typedef _List_iterator<CHeroMarriageInfo, _Nonconst_traits<CHeroMarriageInfo> > TIterator;
typedef back_insert_iterator<vector<CHeroMarriageInfo> > TOut;
template TOut __fastcall copy(TIterator, TIterator, TOut);
}
