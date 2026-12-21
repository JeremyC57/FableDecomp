// class CGameMapCell * __fastcall std::__copy<class CGameMapCell *, class CGameMapCell *, int>(class CGameMapCell *, class CGameMapCell *, class CGameMapCell *, struct std::random_access_iterator_tag co
// Leaf: ??$__copy@PAVCGameMapCell@@PAV1@H@std@@YIPAVCGameMapCell@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006B7920; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_B1; best evidence, one source): the retail caller 0x006B81F0 (CGameMapCell>>::resize) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ??$__copy@PBVCGameMapCell@@PAV1@H@std@@YIPAVCGameMapCell@@PBV1@0PAV1@ABUrandom_access_iterator_tag@0@PAH@Z.
// Model: the caller 0x006B81F0's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
class CGameMapCell {                                        
public:
    unsigned char AtmosThemes[3];                          
    unsigned char AtmosBlends[2];                          
    signed char SoundTheme;                                
    unsigned char Music;                                   
};
namespace std {
struct __false_type { };
struct random_access_iterator_tag { };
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
template <class _InputIter, class _OutputIter>
inline _OutputIter __copy_ptrs(_InputIter __first, _InputIter __last, _OutputIter __result, const __false_type&)
{
    return __copy(__first, __last, __result, random_access_iterator_tag(), (int*)0);
}
template <class _Tp> inline void _Destroy(_Tp* __pointer) { __pointer->~_Tp(); }
template <class _ForwardIterator>
inline void _Destroy(_ForwardIterator __first, _ForwardIterator __last)
{
    for (; __first != __last; ++__first)
        _Destroy(&*__first);
}
template <class _Tp> class allocator { };
template <class _Tp, class _Alloc = allocator<_Tp> >
class vector {                                              
public:
    typedef _Tp* iterator;
    typedef unsigned int size_type;
    _Tp* _M_start;                                         
    _Tp* _M_finish;                                        
    _Tp* _M_end_of_storage;                                
    iterator begin() { return this->_M_start; }
    iterator end() { return this->_M_finish; }
    size_type size() const { return size_type(this->_M_finish - this->_M_start); }
    iterator erase(iterator __first, iterator __last)
    {
        _Tp* __i = __copy_ptrs(__last, this->_M_finish, __first, __false_type());
        _Destroy(__i, this->_M_finish);
        this->_M_finish = __i;
        return __first;
    }
    void insert(iterator __pos, size_type __n, const _Tp& __x) { _M_fill_insert(__pos, __n, __x); }
    void resize(size_type __new_size, const _Tp& __x);
protected:
public:
    void _M_fill_insert(iterator __pos, size_type __n, const _Tp& __x);    
protected:
};
template <class _Tp, class _Alloc>
void vector<_Tp, _Alloc>::resize(size_type __new_size, const _Tp& __x)
{
    if (__new_size < size())
        erase(begin() + __new_size, end());
    else
        insert(end(), __new_size - size(), __x);
}
}
template CGameMapCell * __fastcall std::__copy<CGameMapCell *, CGameMapCell *, int>(CGameMapCell *, CGameMapCell *, CGameMapCell *, std::random_access_iterator_tag const &, int *);
