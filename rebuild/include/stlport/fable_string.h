#ifndef FABLE_STLPORT_STRING_H
#define FABLE_STLPORT_STRING_H
// STLport 4.6.2 _string.h/_string.c excerpts, adapted to this header subset.
// SCOREBOARD selects authenticated4.5.2 integral/null dispatch; see row provenance.
// Copyright (c) 1994 Hewlett-Packard Company; 1996,1997 Silicon Graphics
// Computer Systems, Inc.; 1997 Moscow Center for SPARC Technology;
// 1999 Boris Fomitchev. Permission to use/copy/modify is granted without
// fee provided these notices are retained. Provided as is, without warranty.
#include "stlport/fable_containers.h"   // overlay copy: the repo file sits next to it in rebuild/include/stlport
#include <string.h>
#ifdef FABLE_RETAIL_STLP_STRING_APPEND_RETAIL
// Retail opt-in for the LHNetworkLib units (rows 0x00567400, 0x00567D60 append; 0x005693B0 assign, together with FABLE_RETAIL_STLP_STRING_RANGE_ERASE_PASS28):
// append and assign as retail has them. char_traits copy is STLport 4.6.2's guarded memcpy, assign ends with erase().
// Inline-budget: uninitialized_copy(const char*, ...) is forced in line, as in the landed rows; retail expands all three copies in append.
#include "fable_compiler.h"
#include "rebuild_abi.h"
#endif
#ifdef _MSC_VER
#pragma intrinsic(strlen,memcmp,memcpy,memset)
#endif
namespace std {
#ifdef FABLE_RETAIL_STLP_STRING_SCOREBOARD
// Authenticated original STLport4.5.2 string/type_traits/iterator dispatch, provenance
// /workspace/work/pass11_100_20261102/reference/scoreboard_stl45/SOURCE.json.
template<class T> struct _Is_integer { typedef __false_type _Integral; };
template<> struct _Is_integer<bool> { typedef __true_type _Integral; };
template<> struct _Is_integer<char> { typedef __true_type _Integral; };
template<> struct _Is_integer<signed char> { typedef __true_type _Integral; };
template<> struct _Is_integer<unsigned char> { typedef __true_type _Integral; };
template<> struct _Is_integer<short> { typedef __true_type _Integral; };
template<> struct _Is_integer<unsigned short> { typedef __true_type _Integral; };
template<> struct _Is_integer<int> { typedef __true_type _Integral; };
template<> struct _Is_integer<unsigned int> { typedef __true_type _Integral; };
template<> struct _Is_integer<long> { typedef __true_type _Integral; };
template<> struct _Is_integer<unsigned long> { typedef __true_type _Integral; };
template<> struct _Is_integer<__int64> { typedef __true_type _Integral; };
template<> struct _Is_integer<unsigned __int64> { typedef __true_type _Integral; };
#if !defined(_MSC_VER) || defined(_NATIVE_WCHAR_T_DEFINED)
template<> struct _Is_integer<wchar_t> { typedef __true_type _Integral; };
#endif
template<class I> inline typename iterator_traits<I>::difference_type
__distance(const I& first,const I& last,const random_access_iterator_tag&) { return last-first; }
template<class I> inline typename iterator_traits<I>::difference_type
distance(const I& first,const I& last) { return __distance(first,last,typename iterator_traits<I>::iterator_category()); }
#endif

// Authentic STLport4.6.2 char_traits.h125..150,207..209; native403c60.
template<class C,class I> class __char_traits_base {
#ifdef FABLE_RETAIL_STLP_CHAR_TRAITS_COMPARE_INLINE
// NF73 opt-in (row 0x004091C0 CUserProfileManager::GetSortedSaveNamesAndTimes): STLport 4.6.2 char_traits.h __char_traits_base::compare
// and eq, inline. With FABLE_RETAIL_STLP_CHAR_TRAITS_LENGTH a `text == L""` test folds n to 0 and the loop away: retail tests
// `(finish - start) & ~1` and goes straight to the true arm with no call to the out-of-line compare 0x00403C60 (0x004092D3..0x004092DE).
public:static bool __cdecl eq(const C& c1,const C& c2) { return c1==c2; }
static int __cdecl compare(const C* s1,const C* s2,size_t n) {
    for (size_t i = 0; i < n; ++i)
        if (!eq(s1[i], s2[i]))
            return s1[i] < s2[i] ? -1 : 1;
    return 0;
}
#else
public:static int __cdecl compare(const C*,const C*,size_t);
#endif
#ifdef FABLE_RETAIL_WIDE_LENGTH_PASS33
    static C* move(C* dest, const C* source, size_t count) { return count ? static_cast<C*>(memmove(dest, source, count * sizeof(C))) : dest; }
#endif
#ifdef FABLE_RETAIL_CWIDESTRING_REPLACE_PASS32
    static void assign(C& out, const C& value) { out = value; }
#endif
#ifdef FABLE_RETAIL_STLP_CHAR_TRAITS_LENGTH
    // Opt-in (chunk 2032, row 0x009C47A0 CFileInstaller::AddFile): STLport 4.6.2 char_traits.h __char_traits_base::length, inline.
    // For a literal argument the loop folds to a constant: `filename == L""` tests `(finish - start) & ~1` and pushes n = 0 to the
    // out-of-line compare 0x00403C60 (0x009C4C9A..0x009C4CB5; same shape in the landed 0x0049EF50 / 0x00997F80 local models).
    static size_t __cdecl length(const C* s) {
        const C null_char = C();
        size_t i;
        for (i = 0; !(s[i] == null_char); ++i) { }
        return i;
    }
#endif
};
#ifdef FABLE_RETAIL_CWIDESTRING_REPLACE_PASS32
// STLport's POD pointer copy. The wide append owner expands all three copies.
FABLE_FORCEINLINE unsigned short* uninitialized_copy(const unsigned short* first, const unsigned short* last,
                                                     unsigned short* result) {
    return static_cast<unsigned short*>(__copy_trivial(first, last, result));
}
#endif
template<class C> class char_traits:public __char_traits_base<C,C> {};
template<> class char_traits<char>
{
public:
    typedef char char_type;
#ifdef FABLE_RETAIL_STLP_STRING_RANGE_ERASE_PASS28
    // STLport char_traits::move, verified by the memmove site within retail 00569140.
    static char* move(char* out, const char* in, size_t n) { return n ? static_cast<char*>(memmove(out, in, n)) : out; }
#endif
    static void assign(char& a,const char& b) { a=b; }
    static size_t length(const char* p) { return strlen(p); }
    static int compare(const char* a,const char* b,size_t n) { return memcmp(a,b,n); }
#ifdef FABLE_RETAIL_STLP_CHAR_TRAITS_COPY_OUTOFLINE
    // Opt-in (agentC40, row 0x00564D50): FableWin.pdb ?copy@?$char_traits@D@std@@SAPADPADPBDI@Z as a declaration, for the TU that
    // defines retail's out-of-line copy (STLport 4.6.2 char_traits.h: `return (__n == 0 ? __s1 : (char*)memcpy(__s1, __s2, __n))`,
    // 0x00564D50 `test ecx,ecx ; jne` + `rep movsd / rep movsb`). Default unchanged.
    static char* __cdecl copy(char* a,const char* b,size_t n);
#elif defined(FABLE_RETAIL_STLP_STRING_APPEND_RETAIL)
    // __fastcall: these units are /Gr, so their expanded copy is not retail's __cdecl 0x00564D50.
    static char* FABLE_FASTCALL copy(char* a,const char* b,size_t n) { return n==0?a:(char*)memcpy(a,b,n); }
#else
    static char* copy(char* a,const char* b,size_t n) { return (char*)memmove(a,b,n); }
#endif
#ifdef FABLE_RETAIL_STLP_STRING_FIND
    // Opt-in (chunk 865, row 0x0083F650 LHHttpHeaders::GetHeader): STLport 4.6.2 char_traits.h eq(), used by the find predicates below.
    static bool eq(const char& a,const char& b) { return a==b; }
#endif
};
#ifdef FABLE_RETAIL_STLP_STRING_APPEND_RETAIL
FABLE_FORCEINLINE
#else
inline
#endif
char* uninitialized_copy(const char* first,const char* last,char* result) {
    return (char*)__copy_trivial(first,last,result);
}
#ifdef FABLE_RETAIL_STLP_STRING_FIND
// Opt-in (chunk 865, row 0x0083F650 LHHttpHeaders::GetHeader): STLport 4.6.2 _function_base.h / _string.h / _algo.h pieces behind
// basic_string::find and find_first_not_of. search<const char*,const char*,_Eq_traits> is out of line in retail (0x00567120, declared);
// __find_if<const char*,_Not_within_traits> is out of line too (0x00841900, landed as std_findif_00841900.cpp) but its body is in the
// TU as in STLport, so c2's mod/ref summary knows it never writes through its tag reference (the row's two dispatch-tag temporaries
// then share one argument slot as in retail); auto_inline(off) keeps it a call.
template<class _Traits> struct _Eq_traits                            // binary_function: fable_containers.h
    : public binary_function<typename _Traits::char_type,typename _Traits::char_type,bool> {
    typedef typename _Traits::char_type char_type;
    bool operator()(const char_type& x,const char_type& y) const { return _Traits::eq(x,y); }
};
template<class _Traits> struct _Eq_char_bound {
    typedef typename _Traits::char_type char_type;
    char_type __val;
    _Eq_char_bound(char_type c) : __val(c) { }
    bool operator()(const char_type& c) const { return _Traits::eq(c,__val); }
};
#ifdef FABLE_RETAIL_PASS22_SCOREBOARD_ORIGINAL_SEARCH
// Actual STLport4.6.2 _algobase.c205..263; debug-only checks removed.
template <class _ForwardIter1, class _ForwardIter2, class _BinaryPred>
_ForwardIter1 __fastcall search(_ForwardIter1 __first1, _ForwardIter1 __last1,
                     _ForwardIter2 __first2, _ForwardIter2 __last2,
                     _BinaryPred  __predicate) 
{
    // Test for empty ranges
    if (__first1 == __last1 || __first2 == __last2)
      return __first1;

  // Test for a pattern of length 1.
  _ForwardIter2 __tmp(__first2);
  ++__tmp;
  if (__tmp == __last2) {
    while (__first1 != __last1 && !__predicate(*__first1, *__first2))
      ++__first1;
    return __first1;    
  }
  
  // General case.

  _ForwardIter2 __p1, __p;

  __p1 = __first2; ++__p1;

  //  _ForwardIter1 __current = __first1;

  while (__first1 != __last1) {
    while (__first1 != __last1) {
      if (__predicate(*__first1, *__first2))
        break;
      ++__first1;
    }
    while (__first1 != __last1 && !__predicate(*__first1, *__first2))
      ++__first1;
    if (__first1 == __last1)
      return __last1;

    __p = __p1;
    _ForwardIter1 __current = __first1; 
    if (++__current == __last1) return __last1;

    while (__predicate(*__current, *__p)) {
      if (++__p == __last2)
        return __first1;
      if (++__current == __last1)
        return __last1;
    }

    ++__first1;
  }
  return __first1;
}
#else
template<class _ForwardIter1,class _ForwardIter2,class _BinaryPred>
_ForwardIter1 __fastcall search(_ForwardIter1 first1,_ForwardIter1 last1,_ForwardIter2 first2,_ForwardIter2 last2,
                                _BinaryPred predicate);                                               // 0x00567120
#endif
#pragma auto_inline(off)
template<class _RandomAccessIter,class _Predicate>
_RandomAccessIter __fastcall __find_if(_RandomAccessIter first,_RandomAccessIter last,_Predicate pred,
                                       const random_access_iterator_tag&) {                           // 0x00841900 (landed)
    int tripCount=(last-first)>>2;
    for(;tripCount>0;--tripCount) {
        if(pred(*first)) return first;
        ++first;
        if(pred(*first)) return first;
        ++first;
        if(pred(*first)) return first;
        ++first;
        if(pred(*first)) return first;
        ++first;
    }
    switch(last-first) {
    case 3:
        if(pred(*first)) return first;
        ++first;
    case 2:
        if(pred(*first)) return first;
        ++first;
    case 1:
        if(pred(*first)) return first;
    case 0:
    default:
        return last;
    }
}
#pragma auto_inline(on)
template<class _InputIter,class _Predicate>
inline _InputIter find_if(_InputIter first,_InputIter last,_Predicate pred) {
    return __find_if(first,last,pred,random_access_iterator_tag());
}
template<class _Traits> struct _Not_within_traits {
    typedef const typename _Traits::char_type* _Pointer;
    const _Pointer _M_first;
    const _Pointer _M_last;
    _Not_within_traits(_Pointer f,_Pointer l) : _M_first(f),_M_last(l) { }
    bool operator()(const typename _Traits::char_type& x) const {
        return find_if((_Pointer)_M_first,(_Pointer)_M_last,_Eq_char_bound<_Traits>(x))==(_Pointer)_M_last;
    }
};
#endif
template<class T,class A> class _String_base {
public:
    typedef A allocator_type;
    T* _M_start;
    T* _M_finish;
    _STLP_alloc_proxy<T*,T,A> _M_end_of_storage;
    size_t max_size() const { return size_t(-1)/sizeof(T)-1; }
#ifdef FABLE_RETAIL_STLP_STRING_THROW_INLINE
    // Opt-in (chunk 865, row 0x0083F650): STLport _string.c's helpers are plain members (fable_string_bodies.h keeps them out of line,
    // 0x00565A30 / 0x00565360); in the LHHttpHeaders::GetHeader TU VC7.1 expanded the length error in place (`push "basic_string";
    // call puts; call abort` at 0x0083F7F8). In-class bodies here; do not include fable_string_bodies.h with this opt-in.
    void _M_throw_length_error() const { puts("basic_string");abort(); }
    void _M_throw_out_of_range() const { puts("basic_string");abort(); }
#else
#ifdef FABLE_RETAIL_WIDE_LENGTH_PASS33
    // The throw helper terminates with abort in the wide append owner.
#if defined(FABLE_RETAIL_WIDE_APPEND_LENGTH_ERROR_PASS33) && defined(_MSC_VER)
    __declspec(noreturn)
#endif
#endif
    void _M_throw_length_error() const;
    void _M_throw_out_of_range() const;
#endif
    void _M_allocate_block(size_t n) {
        if(n<=max_size()+1 && n>0) {
            _M_start=_M_end_of_storage.allocate(n);_M_finish=_M_start;_M_end_of_storage._M_data=_M_start+n;
        } else _M_throw_length_error();
    }
    void _M_deallocate_block() { _M_end_of_storage.deallocate(_M_start,_M_end_of_storage._M_data-_M_start); }
    _String_base(const A& a):_M_start(0),_M_finish(0),_M_end_of_storage(a,(T*)0) { }
    _String_base(const A& a,size_t n):_M_start(0),_M_finish(0),_M_end_of_storage(a,(T*)0) { _M_allocate_block(n); }
    ~_String_base() { _M_deallocate_block(); }
};
struct _String_reserve_t { };
template<class C,class Traits=char_traits<C>,class A=allocator<C> >
class basic_string:protected _String_base<C,A> {
    typedef basic_string<C,Traits,A> _Self;
    typedef _String_base<C,A> _Base;
#ifdef FABLE_RETAIL_STLP_STRING_SCOREBOARD
    typedef typename _Is_integer<C>::_Integral _Char_Is_Integral;
#endif
public:
    typedef C* iterator;
    typedef const C* const_iterator;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    typedef A allocator_type;
    typedef _String_reserve_t _Reserve_t;
    static C _M_null() { return C(); }
    enum { npos=-1 };
    allocator_type get_allocator() const { return this->_M_end_of_storage; }
    basic_string();
#ifdef FABLE_RETAIL_WIDE_LENGTH_PASS33
    basic_string(size_type count, C value, const A& a=A());
    _Self& append(size_type count, C value);
    void resize(size_type count, C value);
#endif
    basic_string(const C* s,const A& a=A());
#ifdef FABLE_RETAIL_CWIDESTRING_REPLACE_PASS32
    basic_string(const C* text, size_type count, const A& a=A()) : _Base(a) {
        _M_range_initialize(text, text + count);
    }
#endif
    basic_string(const _Self& s);
    basic_string(_Reserve_t,size_t n,const A& a=A()):_Base(a,n+1) { _M_terminate_string(); }
    template<class I> basic_string(I f,I l,const A& a=A()):_Base(a) {
#ifdef FABLE_RETAIL_STLP_STRING_SCOREBOARD
        typedef typename _Is_integer<I>::_Integral _Integral;
        _M_initialize_dispatch(f,l,_Integral());
#else
        _M_range_initialize(f,l);
#endif
    }
    ~basic_string() { _Destroy(this->_M_start,this->_M_finish+1); }
    size_type size() const { return this->_M_finish-this->_M_start; }
#ifdef FABLE_RETAIL_PASS22_SCOREBOARD_ORIGINAL_EXPLODE
    size_type length() const { return size(); }
#endif
    size_type capacity() const { return this->_M_end_of_storage._M_data-this->_M_start-1; }
    size_type max_size() const { return _Base::max_size(); }
    const C* c_str() const { return this->_M_start; }
    const C* data() const { return this->_M_start; }
    iterator begin() { return this->_M_start; }
    iterator end() { return this->_M_finish; }
    const_iterator begin() const { return this->_M_start; }
    const_iterator end() const { return this->_M_finish; }
    C& operator[](size_type n) { return *(this->_M_start+n); }
    const C& operator[](size_type n) const { return *(this->_M_start+n); }
    _Self& operator=(const _Self& s) { if(&s!=this) assign(s._M_start,s._M_finish); return *this; }
    _Self& operator=(const C* s) { return assign(s,s+Traits::length(s)); }
    _Self& assign(const C* first,const C* last);
#ifdef FABLE_RETAIL_STLP_STRING_RANGE_ERASE_PASS28
    // STLport _string.h erases the tail including its terminator in the move.
    iterator erase(iterator first, iterator last) {
        if (first != last) {
            Traits::move(first, last, this->_M_finish - last + 1);
            iterator new_finish = this->_M_finish - (last - first);
            _Destroy(new_finish + 1, this->_M_finish + 1);
            this->_M_finish = new_finish;
        }
        return first;
    }
#endif
    template<class I> _Self& assign(I first,I last) { return _M_assign_dispatch(first,last,__false_type()); }
    _Self& append(const _Self& s) { return append(s._M_start,s._M_finish); }
    _Self& append(const C* s) { return append(s,s+Traits::length(s)); }
#ifdef FABLE_RETAIL_CWIDESTRING_REPLACE_PASS32
    _Self& append(const C* text, size_type count) { return append(text, text + count); }
#endif
    template<class I> _Self& append(I f,I l) { return _M_append_dispatch(f,l,__false_type()); }
    _Self& operator+=(const _Self& s) { return append(s); }
    _Self& operator+=(const C* s) { return append(s); }
    _Self& operator+=(C c) { push_back(c);return *this; }
#ifdef FABLE_RETAIL_STLP_STRING_FIND
    // Opt-in (chunk 865): STLport 4.6.2 _string.h find(const C*, pos) / find_first_not_of(const C*, pos) and their _string.c bodies.
#ifdef FABLE_RETAIL_PASS22_SCOREBOARD_ORIGINAL_EXPLODE
    size_type find(const _Self& s,size_type pos=0) const { return find(s._M_start,pos,s.size()); }
#endif
    size_type find(const C* s,size_type pos=0) const { return find(s,pos,Traits::length(s)); }
    size_type find(const C* s,size_type pos,size_type n) const {
        if(pos+n>size()) return npos;
        const C* result=search((const C*)this->_M_start+pos,(const C*)this->_M_finish,s,s+n,_Eq_traits<Traits>());
        return result!=this->_M_finish?result-this->_M_start:npos;
    }
    size_type find_first_not_of(const C* s,size_type pos=0) const { return find_first_not_of(s,pos,Traits::length(s)); }
    size_type find_first_not_of(const C* s,size_type pos,size_type n) const {
        if(pos>size()) return npos;
        const C* result=find_if((const C*)this->_M_start+pos,(const C*)this->_M_finish,_Not_within_traits<Traits>((const C*)s,(const C*)s+n));
        return result!=this->_M_finish?result-this->_M_start:npos;
    }
#endif
    _Self substr(size_type pos=0,size_type n=npos) const {
        if(pos>size()) this->_M_throw_out_of_range();
        return _Self(this->_M_start+pos,this->_M_start+pos+(min)(n,size()-pos));
    }
    void reserve(size_type n=0);
#ifdef FABLE_RETAIL_CWIDESTRING_FILL_PASS32
    FABLE_FORCEINLINE _Self& append(size_type n, C c) {
        if (n > max_size() || size() > max_size() - n) this->_M_throw_length_error();
        if (size() + n > capacity()) reserve(size() + (max)(size(), n));
        if (n > 0) {
            uninitialized_fill_n(this->_M_finish + 1, n - 1, c);
            _M_construct_null(this->_M_finish + n);
            Traits::assign(*end(), c);
            this->_M_finish += n;
        }
        return *this;
    }
    void push_back(C c) { append(1, c); }
#else
    void push_back(C c) {
        if(this->_M_finish+1==this->_M_end_of_storage._M_data) reserve(size()+(max)(size(),size_type(1)));
        _M_construct_null(this->_M_finish+1);Traits::assign(*this->_M_finish,c);++this->_M_finish;
    }
#endif
private:
#ifdef FABLE_RETAIL_STLP_STRING_SCOREBOARD
    void _M_construct_null_aux(C* p,const __false_type&) { _Construct(p); }
    void _M_construct_null_aux(C* p,const __true_type&) { *p=0; }
    void _M_construct_null(C* p) { _M_construct_null_aux(p,_Char_Is_Integral()); }
    void _M_terminate_string_aux(const __false_type&) { _M_construct_null(this->_M_finish); }
    void _M_terminate_string_aux(const __true_type&) { *this->_M_finish=0; }
    void _M_terminate_string() { _M_terminate_string_aux(_Char_Is_Integral()); }
    template<class I> void _M_initialize_dispatch(I n,I x,const __true_type&) {
        this->_M_allocate_block(n+1);this->_M_finish=uninitialized_fill_n(this->_M_start,n,x);_M_terminate_string();
    }
    template<class I> void _M_initialize_dispatch(I f,I l,const __false_type&) { _M_range_initialize(f,l); }
#else
    void _M_construct_null(C* p) { *p=C(); }
    void _M_terminate_string() { _M_construct_null(this->_M_finish); }
#endif
#ifdef FABLE_RETAIL_STLP_STRING_CSTR_CTOR_TAGGED
    // B13A opt-in (row 0x008411D0): the tagged range initialise is out of line in retail (<const char*> 0x005672D0, landed); declaration only.
    template<class I> void _M_range_initialize(I f,I l,const forward_iterator_tag&);
#else
    template<class I> void _M_range_initialize(I f,I l,const forward_iterator_tag&) {
#ifdef FABLE_RETAIL_STLP_STRING_SCOREBOARD
        difference_type n=distance(f,l);
#else
        difference_type n=l-f;
#endif
        this->_M_allocate_block(n+1);
        this->_M_finish=uninitialized_copy(f,l,this->_M_start);_M_terminate_string();
    }
#endif
    template<class I> void _M_range_initialize(I f,I l) {
#ifdef FABLE_RETAIL_STLP_STRING_SCOREBOARD
        _M_range_initialize(f,l,typename iterator_traits<I>::iterator_category());
#else
        _M_range_initialize(f,l,forward_iterator_tag());
#endif
    }
    template<class I> _Self& _M_assign_dispatch(I f,I l,const __false_type&);
#ifdef FABLE_RETAIL_CWIDESTRING_REPLACE_PASS24
public:
#endif
    template<class I> _Self& append(I f,I l,const forward_iterator_tag&);
#ifdef FABLE_RETAIL_CWIDESTRING_REPLACE_PASS24
private:
#endif
    template<class I> _Self& _M_append_dispatch(I f,I l,const __false_type&) { return append(f,l,forward_iterator_tag()); }
};
template<class C,class T,class A> basic_string<C,T,A>::basic_string():_Base(allocator_type()) {
    this->_M_start=this->_M_end_of_storage.allocate(8);this->_M_finish=this->_M_start;
    this->_M_end_of_storage._M_data=this->_M_start+8;_M_terminate_string();
}
#if defined(FABLE_RETAIL_STLP_STRING_CSTR_CTOR_TAGGED)
// B13A opt-in (row 0x008411D0 LHHttp2::HelperGetDocument): the body of 0x00568440 as the landed row has it (STLport 4.6 _string.h:
// _String_base(a), then _M_range_initialize(s, s + length(s), forward_iterator_tag()) out of line), visible in the TU and still called
// out of line: c2 then knows the constructor never keeps its allocator's address, so the caller's empty allocator temporary shares a
// frame byte (retail 0x00841306 / 0x00841342 [esp+0Fh]).
template<class C,class T,class A> basic_string<C,T,A>::basic_string(const C* s,const A& a):_Base(a) {
    _M_range_initialize(s,s+T::length(s),forward_iterator_tag());
}
#elif !defined(FABLE_RETAIL_STLP_STRING_CSTR_CTOR_DECL_ONLY)
// (NF193 opt-in, 2026-11-20: FABLE_RETAIL_STLP_STRING_CSTR_CTOR_DECL_ONLY leaves basic_string(const C*, const A&) declared but not
// defined in the TU, for a row whose retail TU calls ??0?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBDABV?$allocator@D@1@@Z
// (0x00568440) out of line: the row then emits no pick-any copy of the constructor's _M_range_initialize<const char*> (0x005672D0), whose
// header body differs from that address (pick-any rule, EXTRA_RULES 2026-11-20). First user: 0x008F9820 LSocket::Open.)
template<class C,class T,class A> basic_string<C,T,A>::basic_string(const C* s,const A& a):_Base(a) {
    _M_range_initialize(s,s+T::length(s));
}
#endif
template<class C,class T,class A> basic_string<C,T,A>::basic_string(const basic_string<C,T,A>& s):_Base(s.get_allocator()) {
    _M_range_initialize(s._M_start,s._M_finish);
}
#ifdef FABLE_RETAIL_CSUBTITLERENDERER_WIDESTRING_EQ_DECL_PASS28
// The ProcessEmbeddedHighlightTags TU calls the externally owned basic_string<unsigned short> equality at 0x0040F0A0.
template<class C,class T,class A> bool __cdecl operator==(const basic_string<C,T,A>&,const basic_string<C,T,A>&);
#else
template<class C,class T,class A> inline bool
__cdecl
operator==(const basic_string<C,T,A>& x,const basic_string<C,T,A>& y) {
    return x.size()==y.size()&&T::compare(x.data(),y.data(),x.size())==0;
}
#endif
#ifdef FABLE_RETAIL_PASS22_SCOREBOARD_ORIGINAL_EXPLODE
#define FABLE_SCOREBOARD_STLP_CALL __cdecl
#else
#define FABLE_SCOREBOARD_STLP_CALL
#endif
template<class C,class T,class A> inline bool FABLE_SCOREBOARD_STLP_CALL operator==(const basic_string<C,T,A>& s,const C* c) {
    size_t n=T::length(c);return s.size()==n&&T::compare(s.data(),c,n)==0;
}
#ifdef FABLE_RETAIL_STLP_STRING_NE_CSTR_OUTOFLINE
// B13A opt-in (row 0x008411D0): retail calls operator!=(const string&, const char*) out of line (0x00566EA0, cdecl). Declaration only.
template<class C,class T,class A> bool __cdecl operator!=(const basic_string<C,T,A>& s,const C* c);
#elif defined(FABLE_RETAIL_STLP_STRING_NE_CSTR_NOINLINE)
// Opt-in (rows 0x005615C0 / 0x00561DC0): the body below, visible but kept out of line (0x00566EA0), so c2 knows the string is not changed.
template<class C,class T,class A>
#ifdef _MSC_VER
__declspec(noinline)
#endif
bool FABLE_SCOREBOARD_STLP_CALL operator!=(const basic_string<C,T,A>& s,const C* c) { return !(s==c); }
#else
template<class C,class T,class A> inline bool FABLE_SCOREBOARD_STLP_CALL operator!=(const basic_string<C,T,A>& s,const C* c) { return !(s==c); }
#endif
template<class C,class T,class A> basic_string<C,T,A> operator+(const C*,const basic_string<C,T,A>&);
template<class C,class T,class A> basic_string<C,T,A> operator+(const basic_string<C,T,A>&,const C*);
typedef basic_string<char> string;
}
#endif
