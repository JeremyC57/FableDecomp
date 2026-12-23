// _global::__copy(const CDefPointer<const CThingBaseDef>* first, const CDefPointer<const CThingBaseDef>* last, back_insert_iterator result, const random_access_iterator_tag&, int*) -- STLport random-access copy of tattoo def pointers into a back inserter: push_back each def (add-ref'd in place, or through the growth path), return the inserter
// Leaf: ??$__copy@PBV?$CDefPointer@$$CBVCThingBaseDef@@@@V?$back_insert_iterator@V?$vector@V?$CDefPointer@$$CBVCThingBaseDef@@@@V?$allocator@V?$CDefPointer@$$CBVCThingBaseDef@@@@@std@@@std@@@std@@H@std@@YI?AV?$back_insert_iterator@V?$vector@V?$CDefPointer@$$CBVCThingBaseDef@@@@V?$allocator@V?$CDefPointer@$$CBVCThingBaseDef@@@@@std@@@std@@@0@PBV?$CDefPointer@$$CBVCThingBaseDef@@@@0V10@ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00721F70, 111 bytes (112 with padding), `ret 10h`.
// Label correction: the catalog "Tattoo_CopyToVector" is descriptive; the body is STLport `__copy(first, last, result,
//   const random_access_iterator_tag&, _Distance*)` instantiated for CDefPointer<const CThingBaseDef> into a
//   back_insert_iterator<vector<...> > (callers 0x0071DE75 Tattoo_ApplyChanges, 0x00722056, 0x007220A6, 0x007682F2).
// Callee: vector::_M_insert_overflow(pos, x, const __false_type&, fill_len, atend) @ 0x005B3275 (thiscall, `ret 14h`).
// Convention: /Gr (link-time __fastcall) returning the inserter by value: back_insert_iterator has a user constructor,
//   so it comes back through the hidden pointer in ecx (ebp); first in edx, then last, the 4-byte inserter by value,
//   the tag reference and the null distance pointer on the stack.
// Shape: `for (n = last - first; n > 0; --n) { *result = *first; ++first; ++result; } return result;` with the
//   inserter's operator= / push_back inlined (as 0x00721D30): the container stays in edi, the down-counter in ebx,
//   the growth call's empty tag on the inserter's argument slot; the n <= 0 exit copies the inserter straight from
//   its slot.
inline void* operator new(unsigned int, void* p) { return p; }
class CDefPointeeBase { public:
    virtual void v00();
    virtual void Release();                             // slot 1 (+0x04)
    long RefCount;                                      // +0x04
};
class CThingBaseDef;
template <class T> class CDefPointer { public:
    CDefPointeeBase* Object;
    CDefPointer(const CDefPointer& other) : Object(other.Object)
    {
        if (Object)
            ++Object->RefCount;
    }
};
typedef CDefPointer<const CThingBaseDef> TDefPtr;
namespace std {
struct __false_type { __false_type() {} };
struct random_access_iterator_tag { random_access_iterator_tag() {} };
template <class T1, class T2>
inline void _Construct(T1* p, const T2& value) { new (p) T1(value); }
template <class T> class allocator;
template <class Container> class back_insert_iterator;
template <class T, class Alloc = allocator<T> > class vector {     // STLport 4.6, 12 bytes
public:
    typedef T value_type;
protected:
    template <class Container> friend class back_insert_iterator;
    T* _M_start;                                        // +0x00
    T* _M_finish;                                       // +0x04
    T* _M_end_of_storage;                               // +0x08
    void _M_insert_overflow(T* pos, const T& x, const __false_type&, unsigned int fill_len, bool atend);   // 0x005B3275
};
template <class Container> class back_insert_iterator {
protected:
    Container* container;                               // +0x00
public:
    explicit back_insert_iterator(Container& x) : container(&x) {}
    // Fidelity: scaffolding, not retail: STLport writes container->push_back(value); its body is written out here, because this speed-mode
    //   object would carry an unused copy of push_back that differs from the size-mode home 0x005B3325.
    back_insert_iterator& operator=(const typename Container::value_type& value)
    {
        Container* const c = container;
        if (c->_M_finish != c->_M_end_of_storage) {
            _Construct(c->_M_finish, value);
            ++c->_M_finish;
        } else
            c->_M_insert_overflow(c->_M_finish, value, __false_type(), 1UL, true);
        return *this;
    }
    back_insert_iterator& operator*() { return *this; }
    back_insert_iterator& operator++() { return *this; }
    back_insert_iterator& operator++(int) { return *this; }
};
template <class InputIter, class OutputIter, class Distance>
OutputIter __fastcall __copy(InputIter first, InputIter last, OutputIter result, const random_access_iterator_tag&, Distance*)
{
    for (Distance n = last - first; n > 0; --n) {
        *result = *first;
        ++first;
        ++result;
    }
    return result;
}
typedef back_insert_iterator<vector<TDefPtr> > TInserter;
template TInserter __fastcall __copy(const TDefPtr*, const TDefPtr*, TInserter, const random_access_iterator_tag&, int*);
}
