// struct std::pair<class C3DVector, bool> * __fastcall std::__uninitialized_copy<struct std::pair<class C3DVector, bool> *, struct std::pair<class C3DVector, bool> *>(struct std::pair<class C3DVector, b
// Leaf: ??$__uninitialized_copy@PAU?$pair@VC3DVector@@_N@std@@PAU12@@std@@YIPAU?$pair@VC3DVector@@_N@0@PAU10@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006EFEC0; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_B1; best evidence, one source): the retail caller 0x006F3260 () binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?__uninitialized_copy@std@@YIPAU?$pair@UC3DVector@FableCopy_006efec0@@_N@FableCopy_006efec0@@PBU23@0PAU23@ABU_....
// Model: the caller 0x006F3260's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
extern "C" void* __cdecl malloc(unsigned int size);
extern "C" void __cdecl free(void* block);
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
#pragma pack(push, 1)
#include "engine/C3DVector.h"
#pragma pack(pop)
namespace std {
struct __false_type { __false_type() {} };
template<class T1, class T2> struct pair {
    T1 first;
    T2 second;
    pair(const pair<T1, T2>& o) : first(o.first), second(o.second) {}    
};
template<class T> inline const T& (max)(const T& a, const T& b) { return a < b ? b : a; }
template<class T1, class T2> inline void _Construct(T1* pointer, const T2& value) { new (pointer) T1(value); }
#pragma auto_inline(off)
template<class InputIter, class ForwardIter>
__declspec(noinline) ForwardIter __fastcall __uninitialized_copy(InputIter first, InputIter last, ForwardIter result, const __false_type&)
{
    ForwardIter cur = result;
    for (; first != last; ++first, ++cur)
        _Construct(&*cur, *first);
    return cur;
}
template<class ForwardIter, class Size, class T>
__declspec(noinline) ForwardIter __fastcall __uninitialized_fill_n(ForwardIter first, Size n, const T& x, const __false_type&)
{
    ForwardIter cur = first;
    for (; n > 0; --n, ++cur)
        _Construct(&*cur, x);
    return cur;
}
#pragma auto_inline(on)
template<class T> class allocator { public: allocator() {} };
template<class T, class Alloc = allocator<T> > class vector {
public:
    T* _M_start;                                           
    T* _M_finish;                                          
    T* _M_end_of_storage;                                  
    unsigned int size() const { return unsigned int(_M_finish - _M_start); }
    void _M_clear()
    {
        if (_M_start)
            free(_M_start);
    }
    void _M_set(T* s, T* f, T* e)
    {
        _M_start = s;
        _M_finish = f;
        _M_end_of_storage = e;
    }
    void _M_insert_overflow(T* position, const T& x, const __false_type&, unsigned int fill_len, bool atend);
};
template<class T, class Alloc>
void vector<T, Alloc>::_M_insert_overflow(T* position, const T& x, const __false_type&, unsigned int fill_len, bool atend)
{
    const unsigned int old_size = size();
    const unsigned int len = old_size + (max)(old_size, fill_len);
    T* new_start = len ? (T*)malloc(len * sizeof(T)) : 0;
    T* new_finish = __uninitialized_copy(_M_start, position, new_start, __false_type());
    if (fill_len == 1) {
        _Construct(new_finish, x);
        ++new_finish;
    }
    else
        new_finish = __uninitialized_fill_n(new_finish, fill_len, x, __false_type());
    if (!atend)
        new_finish = __uninitialized_copy(position, _M_finish, new_finish, __false_type());
    _M_clear();
    _M_set(new_start, new_finish, new_start + len);
}
}
template std::pair<C3DVector, bool> * __fastcall std::__uninitialized_copy<std::pair<C3DVector, bool> *, std::pair<C3DVector, bool> *>(std::pair<C3DVector, bool> *, std::pair<C3DVector, bool> *, std::pair<C3DVector, bool> *, std::__false_type const &);
