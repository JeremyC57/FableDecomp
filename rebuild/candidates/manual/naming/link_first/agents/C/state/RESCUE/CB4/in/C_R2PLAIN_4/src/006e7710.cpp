// Leaf: ?GetTimer@CGameScriptInterface@@UBEJJ@Z

struct Node { char pad[0x14]; long value; /* +0x14 */ };


namespace std {
template <class _T1, class _T2> struct pair;
template <class _Tp> struct less;
template <class _Tp> class allocator;
template <class _Tp> struct _Select1st;
template <class _Tp> struct _Identity;
template <class _Tp> struct _Const_traits;
template <class _Tp> struct _Nonconst_traits;
template <class _Value, class _Traits> struct _Rb_tree_iterator;
template <class _Key, class _Value, class _KeyOfValue, class _Compare, class _Alloc> class _Rb_tree;
}
namespace std { template <> struct _Rb_tree_iterator<pair<const long, long>, _Const_traits<pair<const long, long> > > { Node* p; }; }
namespace std {
template <> class _Rb_tree<long, pair<const long, long>, _Select1st<pair<const long, long> >, less<long>, allocator<pair<const long, long> > > {public:
    Node* begin;                 // +0x0  m_pBegin
    Node* end;                   // +0x4
    _Rb_tree_iterator<pair<const long, long>, _Const_traits<pair<const long, long> > > find(const long& key) const;
};
}
typedef std::_Rb_tree<long, std::pair<const long, long>, std::_Select1st<std::pair<const long, long> >, std::less<long>, std::allocator<std::pair<const long, long> > > TimerMap;

class CGameScriptInterface { public:
    char pad[0x38];
    TimerMap map;                // +0x3c
    virtual long GetTimer(long key) const;
};

long CGameScriptInterface::GetTimer(long key) const
{
    const TimerMap* m = &this->map;
    std::_Rb_tree_iterator<std::pair<const long, long>, std::_Const_traits<std::pair<const long, long> > > it = m->find(key);
    if (it.p != m->begin)
        return it.p->value;
    return 0;
}
