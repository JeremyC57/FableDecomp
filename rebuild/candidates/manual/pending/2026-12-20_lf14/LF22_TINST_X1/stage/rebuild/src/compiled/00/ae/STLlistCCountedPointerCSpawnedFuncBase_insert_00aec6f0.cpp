// public: struct std::_List_iterator<class CCountedPointer<class NParticleEngine::CParticleEmitter>, struct std::_Nonconst_traits<class CCountedPointer<class NParticleEngine::CParticleEmitter>>> __thisc
// Leaf: ?insert@?$list@V?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@V?$allocator@V?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@std@@@std@@QAE?AU?$_List_iterator@V?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@std@@@2@U32@ABV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AEC6F0; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF22_TINST_X1; best evidence, one source): the retail caller 0x00AEB060 (NParticleEngine::CParticleEmitterList::Insert) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?insert@?$list@V?$CCountedPointer@VCSpawnedFuncBase@@@@@@QAE?AU?$_List_iterator@V?$CCountedPointer@VCSpawnedFu....
// Model: the caller 0x00AEB060's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at bcbf7b4e7f).
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
#include "engine/CCountedPointer.h"
extern "C" void* __cdecl malloc(unsigned int size);
extern "C" void __cdecl free(void* p);
inline void* operator new(unsigned int, void* p) { return p; }
namespace NParticleEngine {
class CParticleEmitter {
public:
    unsigned char  _pad00[0x40];
    unsigned short Priority : 3;                     
    unsigned short IsScreenDisplacement : 1;
    unsigned short ReadZBuffer : 1;
    unsigned short Dead : 1;
    unsigned short ParticleCreationDisabled : 1;
    unsigned short ContinuousEmitter : 1;
    unsigned short Initialised : 1;
    unsigned short _bits9 : 7;
    bool IsDead() const { return Dead; }
};
}
namespace std {
template <class _Tp> class allocator {
public:
    allocator() { }
    _Tp* allocate(unsigned int __n) { return __n != 0 ? (_Tp*)malloc(__n * sizeof(_Tp)) : 0; }
    void deallocate(_Tp* __p, unsigned int) { if (__p != 0) free(__p); }
};
template <class _Value, class _Tp, class _MaybeReboundAlloc>
class _STLP_alloc_proxy : public _MaybeReboundAlloc {
public:
    _Value _M_data;
};
template <class _T1, class _T2> inline void _Construct(_T1* __p, const _T2& __val) { new (__p) _T1(__val); }
template <class _Tp> inline void _Destroy(_Tp* __pointer) { __pointer->~_Tp(); }
struct _List_node_base {
    _List_node_base* _M_next;
    _List_node_base* _M_prev;
};
template <class _Tp> struct _List_node : public _List_node_base {
    _Tp _M_data;
};
struct input_iterator_tag { };
template <class _InputIterator>
inline int __distance(const _InputIterator& __first, const _InputIterator& __last, const input_iterator_tag&)
{
    int __n = 0;
    _InputIterator __it(__first);
    while (__it != __last) {
        ++__it;
        ++__n;
    }
    return __n;
}
template <class _InputIterator>
inline int distance(const _InputIterator& __first, const _InputIterator& __last)
{
    return __distance(__first, __last, input_iterator_tag());
}
struct _List_iterator_base {
    _List_node_base* _M_node;
    _List_iterator_base(_List_node_base* __x) : _M_node(__x) { }
    _List_iterator_base(const _List_iterator_base& __x) : _M_node(__x._M_node) { }
    void _M_incr() { _M_node = _M_node->_M_next; }
    void _M_decr() { _M_node = _M_node->_M_prev; }
    bool operator==(const _List_iterator_base& __y) const { return _M_node == __y._M_node; }
    bool operator!=(const _List_iterator_base& __y) const { return _M_node != __y._M_node; }
};
template <class _Tp> struct _Nonconst_traits {
    typedef _Tp& reference;
};
template <class _Tp, class _Traits> struct _List_iterator : public _List_iterator_base {
    typedef _List_iterator<_Tp, _Traits> _Self;
    typedef _List_node<_Tp> _Node;
    _List_iterator(_List_node_base* __x) : _List_iterator_base(__x) { }
    _List_iterator(const _Self& __x) : _List_iterator_base(__x._M_node) { }
    typename _Traits::reference operator*() const { return ((_Node*)_M_node)->_M_data; }
    _Self& operator++() { this->_M_incr(); return *this; }
    _Self& operator--() { this->_M_decr(); return *this; }
};
template <class _Tp, class _Alloc> class _List_base {
protected:
    typedef _List_node<_Tp> _Node;
    _STLP_alloc_proxy<_List_node_base*, _Node, allocator<_Node> > _M_node;
};
template <class _Tp, class _Alloc = allocator<_Tp> >
class list : protected _List_base<_Tp, _Alloc> {
    typedef _List_base<_Tp, _Alloc> _Base;
    typedef list<_Tp, _Alloc> _Self;
public:
    typedef unsigned int size_type;
    typedef _List_node<_Tp> _Node;
    typedef _List_iterator<_Tp, _Nonconst_traits<_Tp> > iterator;

    iterator begin() const { return iterator(this->_M_node._M_data->_M_next); }
    iterator end() const { return iterator(this->_M_node._M_data); }
    size_type size() const
    {
        size_type __result = distance(begin(), end());
        return __result;
    }
protected:
    _Node* _M_create_node(const _Tp& __x)
    {
        _Node* __p = (_Node*)this->_M_node.allocate(1);
        _Construct(&__p->_M_data, __x);
        return __p;
    }
public:
    iterator insert(iterator __position, const _Tp& __x)
    {
        _Node* __tmp = _M_create_node(__x);
        _List_node_base* __n = __position._M_node;
        _List_node_base* __p = __n->_M_prev;
        __tmp->_M_next = __n;
        __tmp->_M_prev = __p;
        __p->_M_next = __tmp;
        __n->_M_prev = __tmp;
        return iterator(__tmp);
    }
    void push_front(const _Tp& __x) { insert(begin(), __x); }
    void push_back(const _Tp& __x) { insert(end(), __x); }
    iterator erase(iterator __position)
    {
        _List_node_base* __next_node = __position._M_node->_M_next;
        _List_node_base* __prev_node = __position._M_node->_M_prev;
        _Node* __n = (_Node*)__position._M_node;
        __prev_node->_M_next = __next_node;
        __next_node->_M_prev = __prev_node;
        _Destroy(&__n->_M_data);
        this->_M_node.deallocate(__n, 1);
        return iterator(__next_node);
    }
};
}
namespace NParticleEngine {
class CParticleEmitterList {
public:
    typedef std::list<CCountedPointer<CParticleEmitter> > TEmitterList;
    TEmitterList Active;                                     
    long MaxActiveEmitters;                                  
    bool Insert(CCountedPointer<CParticleEmitter>& emitter);
};
}

template std::_List_iterator<CCountedPointer<NParticleEngine::CParticleEmitter>, std::_Nonconst_traits<CCountedPointer<NParticleEngine::CParticleEmitter> > > std::list<CCountedPointer<NParticleEngine::CParticleEmitter>, std::allocator<CCountedPointer<NParticleEngine::CParticleEmitter> > >::insert(std::_List_iterator<CCountedPointer<NParticleEngine::CParticleEmitter>, std::_Nonconst_traits<CCountedPointer<NParticleEngine::CParticleEmitter> > >, CCountedPointer<NParticleEngine::CParticleEmitter> const &);
