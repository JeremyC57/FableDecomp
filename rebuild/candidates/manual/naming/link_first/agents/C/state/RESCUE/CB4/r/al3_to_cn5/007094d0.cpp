// void __fastcall std::_Destroy<class std::vector<class CTCHeroAttachableAppearanceModifiers::CModifierEntry>>(class std::vector<class CTCHeroAttachableAppearanceModifiers::CModifierEntry> *, class std:
// Leaf: ??$_Destroy@V?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@YIXPAV?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@0@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007094D0; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF22_TINST_B1; best evidence, one source): the retail caller 0x00709660 () binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?_Destroy@std@@YIXPAU?$CRetailVector@K@FableDestroy_007094d0@@0@Z.
// Model: the caller 0x00709660's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at 61ffd082fe).
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
extern "C" void* __cdecl malloc(unsigned int size);
extern "C" void __cdecl free(void* block);
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
class CTCHeroAttachableAppearanceModifiers {
public:
    class CModifierEntry {                       
    public:
        long DefIndex;                           
        bool Rendered;                           
    };
};
typedef CTCHeroAttachableAppearanceModifiers::CModifierEntry CModifierEntry;
namespace std {
struct __false_type { __false_type() {} };
struct random_access_iterator_tag { random_access_iterator_tag() {} };
template<class T1, class T2> inline void _Construct(T1* p, const T2& value) { new (p) T1(value); }
template<class T> class allocator {
public:
    allocator() {}
    T* allocate(unsigned int n) { return n != 0 ? (T*)malloc(n * sizeof(T)) : 0; }
    void deallocate(T* p, unsigned int) { if (p) free(p); }
};
template <class T, class _Alloc = allocator<T> > class vector;
template<> class vector<CModifierEntry> {
public:
    CModifierEntry* _M_start;                    
    CModifierEntry* _M_finish;                   
    CModifierEntry* _M_end_of_storage;           
    vector(const vector& x);
    vector& operator=(const vector& x);          
    ~vector() { if (_M_start) free(_M_start); }
};
#pragma auto_inline(off)
template <class _RandomAccessIter, class _OutputIter, class _Distance>
__declspec(noinline) _OutputIter __fastcall __copy(_RandomAccessIter __first, _RandomAccessIter __last, _OutputIter __result,
                                                   const random_access_iterator_tag&, _Distance*)
{
    for (_Distance __n = __last - __first; __n > 0; --__n) {
        *__result = *__first;
        ++__first;
        ++__result;
    }
    return __result;
}
template <class T> __declspec(noinline) void __fastcall _Destroy(T* first, T* last)
{
    for (; first != last; ++first)
        first->~T();
}
template <class T> __declspec(noinline) T* __fastcall __uninitialized_copy(const T* first, const T* last, T* result, const __false_type&)
{
    for (; first != last; ++first, ++result)
        _Construct(result, *first);
    return result;
}
#pragma auto_inline(on)
template <class _Tp>
inline _Tp* __copy_ptrs(const _Tp* __first, const _Tp* __last, _Tp* __result, const __false_type&)
{
    return __copy(__first, __last, __result, random_access_iterator_tag(), (int*)0);
}
template <class T, class _Alloc = allocator<T> > class vector {
public:
    T* _M_start;                                 
    T* _M_finish;                                
    T* _M_end_of_storage;                        
    allocator<T> _M_alloc() const { return allocator<T>(); }
    unsigned int size() const { return (unsigned int)(_M_finish - _M_start); }
    unsigned int capacity() const { return (unsigned int)(_M_end_of_storage - _M_start); }
#pragma auto_inline(off)
     
    __declspec(noinline) T* _M_allocate_and_copy(unsigned int n, const T* first, const T* last)
    {
        T* result = _M_alloc().allocate(n);
        __uninitialized_copy(first, last, result, __false_type());
        return result;
    }
     
    __declspec(noinline) void _M_clear()
    {
        _Destroy(_M_start, _M_finish);
        _M_alloc().deallocate(_M_start, capacity());
    }
#pragma auto_inline(on)
    vector& operator=(const vector& x);
};
template <class T, class _Alloc>
vector<T, _Alloc>& vector<T, _Alloc>::operator=(const vector<T, _Alloc>& __x)
{
    if (&__x != this) {
        const unsigned int __xlen = __x.size();
        if (__xlen > capacity()) {
            T* __tmp = _M_allocate_and_copy(__xlen, (const T*)__x._M_start + 0, (const T*)__x._M_finish + 0);
protected:
            _M_clear();
public:
            this->_M_start = __tmp;
            this->_M_end_of_storage = this->_M_start + __xlen;
        }
        else if (size() >= __xlen) {
            T* __i = __copy_ptrs((const T*)__x._M_start + 0, (const T*)__x._M_finish + 0, (T*)this->_M_start, __false_type());
            _Destroy(__i, this->_M_finish);
        }
        else {
            __copy_ptrs((const T*)__x._M_start, (const T*)__x._M_start + size(), (T*)this->_M_start, __false_type());
            __uninitialized_copy((const T*)__x._M_start + size(), (const T*)__x._M_finish + 0, this->_M_finish, __false_type());
        }
        this->_M_finish = this->_M_start + __xlen;
    }
    return *this;
}
}

template void __fastcall std::_Destroy<std::vector<CTCHeroAttachableAppearanceModifiers::CModifierEntry> >(std::vector<CTCHeroAttachableAppearanceModifiers::CModifierEntry> *, std::vector<CTCHeroAttachableAppearanceModifiers::CModifierEntry> *);
