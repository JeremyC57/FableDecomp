// class CGameMapCell * __fastcall std::__uninitialized_copy<class CGameMapCell const *, class CGameMapCell *>(class CGameMapCell const *, class CGameMapCell const *, class CGameMapCell *, struct __false
// Leaf: ??$__uninitialized_copy@PBVCGameMapCell@@PAV1@@std@@YIPAVCGameMapCell@@PBV1@0PAV1@ABU__false_type@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006B7BB0; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF23_ALIAS_3; best evidence, one source): the retail caller 0x006B7F70 () binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?__uninitialized_copy@std@@YIPAUCGameMapCell@FableCopy_006b7bb0@@PBU23@0PAU23@ABU__false_type@@@Z.
// Model: the caller 0x006B7F70's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at 6ddb236f0f).
// Link: other callers resolve through the alias table (owner decision 2026-12-21, rows with a third caller spelling):
//   0x006B8050 binds this address as ??$__uninitialized_copy@PAVCGameMapCell@@PAV1@@std@@YIPAVCGameMapCell@@PAV1@00ABU__false_type@0@@Z
extern "C" void* __cdecl malloc(unsigned int size);
extern "C" void __cdecl free(void* p);
inline void* operator new(unsigned int, void* p) { return p; }
struct __false_type { __false_type() { } };
class CGameMapCell { public:                                    
    unsigned char AtmosThemes[3];                        
    unsigned char AtmosBlends[2];                        
    signed char   SoundTheme;                            
    unsigned char Music;                                 
    CGameMapCell() { }
};
namespace std {
template <class T> inline const T& (max)(const T& a, const T& b) { return a < b ? b : a; }
template <class T1, class T2> inline void _Construct(T1* p, const T2& value) { new (p) T1(value); }
template <class T> inline void _Destroy(T*, T*) { }
#pragma auto_inline(off)
template <class InputIter, class ForwardIter>
ForwardIter __fastcall __uninitialized_copy(InputIter first, InputIter last, ForwardIter result, const __false_type&)    
{
    ForwardIter cur = result;
    for (; first != last; ++first, ++cur)
        _Construct(&*cur, *first);
    return cur;
}
template <class ForwardIter, class Size, class T>
ForwardIter __fastcall __uninitialized_fill_n(ForwardIter first, Size n, const T& x, const __false_type&)               
{
    ForwardIter cur = first;
    for (; n > 0; --n, ++cur)
        _Construct(cur, x);
    return cur;
}
#pragma auto_inline(on)
template <class T> class allocator {
public:
    allocator() { }
    allocator(const allocator&) { }
    T* allocate(unsigned int n) { return n != 0 ? (T*)malloc(n * sizeof(T)) : 0; }
    void deallocate(T* p, unsigned int) { if (p != 0) free(p); }
};
template <class V, class A> struct _STLP_alloc_proxy : public A {
    V _M_data;
};
template <class T, class A> class _Vector_base {
public:
    T* _M_start;                                          
    T* _M_finish;                                         
    _STLP_alloc_proxy<T*, A> _M_end_of_storage;           
};
template <class T, class A = allocator<T> > class vector : protected _Vector_base<T, A> {
public:
    typedef T* pointer;
    unsigned int size() const { return (unsigned int)(this->_M_finish - this->_M_start); }
    protected:
    void _M_clear()
    {
        _Destroy(this->_M_start, this->_M_finish);
        this->_M_end_of_storage.deallocate(this->_M_start, this->_M_end_of_storage._M_data - this->_M_start);
    }
    public:
    protected:
    void _M_set(pointer s, pointer f, pointer e)
    {
        this->_M_start = s;
        this->_M_finish = f;
        this->_M_end_of_storage._M_data = e;
    }
    public:
    protected:
    void _M_insert_overflow(pointer position, const T& x, const __false_type&, unsigned int fill_len, bool atend);
    public:
};
template <class T, class A>
void vector<T, A>::_M_insert_overflow(pointer position, const T& x, const __false_type&, unsigned int fill_len, bool atend)
{
    const unsigned int old_size = size();
    const unsigned int len = old_size + (max)(old_size, fill_len);

    pointer new_start = this->_M_end_of_storage.allocate(len);
    pointer new_finish = new_start;
    new_finish = __uninitialized_copy((const T*)this->_M_start, (const T*)position, new_start, __false_type());
    if (fill_len == 1) {
        _Construct(new_finish, x);
        ++new_finish;
    } else
        new_finish = __uninitialized_fill_n(new_finish, fill_len, x, __false_type());
    if (!atend)
        new_finish = __uninitialized_copy((const T*)position, (const T*)this->_M_finish, new_finish, __false_type());
    _M_clear();
    _M_set(new_start, new_finish, new_start + len);
}
}

template CGameMapCell * __fastcall std::__uninitialized_copy<CGameMapCell const *, CGameMapCell *>(CGameMapCell const *, CGameMapCell const *, CGameMapCell *, __false_type const &);
