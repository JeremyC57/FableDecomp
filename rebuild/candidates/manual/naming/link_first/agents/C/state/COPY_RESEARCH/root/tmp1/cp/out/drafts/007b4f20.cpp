// std::back_insert_iterator<vector<CCrimeWaitingForBribe> >::operator=(const CCrimeWaitingForBribe& value) -- append one bribe record through the iterator's vector (STLport push_back inlined: construct in place, or grow through _M_insert_overflow) and return the iterator
// Leaf: ??4?$back_insert_iterator@V?$vector@VCCrimeWaitingForBribe@@V?$allocator@VCCrimeWaitingForBribe@@@std@@@std@@@std@@QAEAAV01@ABVCCrimeWaitingForBribe@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007B4F20, 69 bytes (+11 int3), thiscall `ret 4`, returns this.
// Callees: vector<CCrimeWaitingForBribe>::_M_insert_overflow(pointer, const T&, const __false_type&, size_type, bool)
//   0x007B4BE0 (`ret 14h`; element loops, no memmove: STLport's __false_type path).
// Identity: no direct callers (an emitted COMDAT of the CTCGuard TU, whose save path copies the guard's
//   deque<CCrimeWaitingForBribe> PendingCrimes into a vector through back_inserter: copy 0x007B52B0 -> __copy_aux
//   0x007B51B0 -> __copy 0x007B5030). Catalog label "std_pair_InsertAt" is descriptive.
// Shape: STLport `container->push_back(value); return *this;` with push_back = `if (_M_finish != _M_end_of_storage)
//   { _Construct(_M_finish, x); ++_M_finish; } else _M_insert_overflow(_M_finish, x, __false_type(), 1, true);` -- the
//   placement-new null test, the 8-byte record copied through edi/edx, `add [ecx+4],8`. The empty tag temporary is
//   homed on the value's argument slot (`lea edx,[esp+10h]` pushed before the value itself): VC7.1 does that only when
//   it sees the body of _M_insert_overflow (below, the text of its row), which never touches the (unnamed) tag.
extern "C" void* __cdecl malloc(unsigned int size);        // 0x00BFEA0E
extern "C" void __cdecl free(void* block);                 // 0x00BFEA14
inline void* operator new(unsigned int, void* p) { return p; }

class CCrimeWaitingForBribe {                               // 8 bytes
public:
    long DeedHandle;                                        // +0x00
    long Type;                                              // +0x04 EOpinionDeedType
};

namespace std {
struct __false_type { __false_type() { } };
template <class _Tp> inline const _Tp& (max)(const _Tp& __a, const _Tp& __b) { return __a < __b ? __b : __a; }

template <class _T1, class _T2> inline void _Construct(_T1* __p, const _T2& __val) { new (__p) _T1(__val); }

template <class _InputIter, class _ForwardIter>
inline _ForwardIter __uninitialized_copy(_InputIter __first, _InputIter __last, _ForwardIter __result, const __false_type&)
{
    _ForwardIter __cur = __result;
    for (; __first != __last; ++__first, ++__cur)
        _Construct(&*__cur, *__first);
    return __cur;
}

template <class _ForwardIter, class _Size, class _Tp>
inline _ForwardIter __uninitialized_fill_n(_ForwardIter __first, _Size __n, const _Tp& __x, const __false_type&)
{
    _ForwardIter __cur = __first;
    for (; __n > 0; --__n, ++__cur)
        _Construct(&*__cur, __x);
    return __cur;
}

template <class _Tp> class allocator {
public:
    _Tp* allocate(unsigned int __n) { return __n != 0 ? (_Tp*)malloc(__n * sizeof(_Tp)) : 0; }
    void deallocate(_Tp* __p, unsigned int) { if (__p != 0) free(__p); }
};

template <class _Value, class _Alloc> class _STLP_alloc_proxy : public _Alloc {
public:
    _Value _M_data;
};

template <class _Tp, class _Alloc> class _Vector_base {
public:
    _Tp* _M_start;                                          // +0x00
    _Tp* _M_finish;                                         // +0x04
    _STLP_alloc_proxy<_Tp*, _Alloc> _M_end_of_storage;      // +0x08
};

// vector and its growth path: the text of the row 0x007B4BE0 (STLport 4.6 vector.c), whose body VC7.1 sees in this unit and calls.
template <class _Tp, class _Alloc = allocator<_Tp> > class vector : public _Vector_base<_Tp, _Alloc> {
public:
    typedef _Tp value_type;
    typedef _Tp* pointer;
    typedef unsigned int size_type;
    size_type size() const { return size_type(this->_M_finish - this->_M_start); }
    void push_back(const _Tp& __x)
    {
        if (this->_M_finish != this->_M_end_of_storage._M_data) {
            _Construct(this->_M_finish, __x);
            ++this->_M_finish;
        }
        else
            _M_insert_overflow(this->_M_finish, __x, __false_type(), 1UL, true);
    }
protected:
    void _M_clear()
    {
        this->_M_end_of_storage.deallocate(this->_M_start, this->_M_end_of_storage._M_data - this->_M_start);
    }
    void _M_set(pointer __s, pointer __f, pointer __e)
    {
        this->_M_start = __s;
        this->_M_finish = __f;
        this->_M_end_of_storage._M_data = __e;
    }
    void _M_insert_overflow(pointer __position, const _Tp& __x, const __false_type&, size_type __fill_len,
                            bool __atend = false);                      // 0x007B4BE0
};

template <class _Tp, class _Alloc>
void vector<_Tp, _Alloc>::_M_insert_overflow(pointer __position, const _Tp& __x, const __false_type&,
                                             size_type __fill_len, bool __atend)
{
    const size_type __old_size = size();
    const size_type __len = __old_size + (max)(__old_size, __fill_len);

    pointer __new_start = this->_M_end_of_storage.allocate(__len);
    pointer __new_finish = __new_start;
    __new_finish = __uninitialized_copy(this->_M_start, __position, __new_start, __false_type());
    // handle insertion
    if (__fill_len == 1) {
        _Construct(__new_finish, __x);
        ++__new_finish;
    } else
        __new_finish = __uninitialized_fill_n(__new_finish, __fill_len, __x, __false_type());
    if (!__atend)
        // copy remainder
        __new_finish = __uninitialized_copy(__position, this->_M_finish, __new_finish, __false_type());
    _M_clear();
    _M_set(__new_start, __new_finish, __new_start + __len);
}

template <class _Container> class back_insert_iterator {
protected:
    _Container* container;
public:
    explicit back_insert_iterator(_Container& __x) : container(&__x) { }
    back_insert_iterator<_Container>& operator=(const typename _Container::value_type& __value)
    {
        container->push_back(__value);
        return *this;
    }
};

template class back_insert_iterator<vector<CCrimeWaitingForBribe> >;
}