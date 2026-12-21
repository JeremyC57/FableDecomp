// class CShoveHaPennyRegionDef * __fastcall std::__uninitialized_copy<class CShoveHaPennyRegionDef *, class CShoveHaPennyRegionDef *>(class CShoveHaPennyRegionDef *, class CShoveHaPennyRegionDef *, clas
// Leaf: ??$__uninitialized_copy@PAVCShoveHaPennyRegionDef@@PAV1@@std@@YIPAVCShoveHaPennyRegionDef@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007D22F0; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_B1; best evidence, one source): the retail caller 0x007D23B0 () binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ??$__uninitialized_copy@PBVCShoveHaPennyRegionDef@@PAV1@@std@@YIPAVCShoveHaPennyRegionDef@@PBV1@0PAV1@ABU__fal....
// Model: the caller 0x007D23B0's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
class CResourceList;
class CResource {                                           
public:
    virtual ~CResource();                                   
    long           m_refCount;                              
    CResourceList* ResourceList;                            
    CResource*     PrevResource;                            
    CResource*     NextResource;                            
    unsigned long  ResourceSize;                            
    unsigned long  LastUsedFrame;                           
};
class CDefPointeeBase : public CResource {                  
public:
    ~CDefPointeeBase() { }
};
class CDefinitionManager;
#pragma pack(push, 1)
class CDefClassBase : public CDefPointeeBase {              
public:
    CDefinitionManager* PDefManager;                        
    unsigned long       GlobalIndex;                        
    unsigned char       Setup : 1;                          
    unsigned char       Template : 1;                       
    unsigned char       DefaultValsApplied : 1;             
    CDefClassBase(const CDefClassBase& other);              
};
#pragma pack(pop)
class CShoveHaPennyRegionDef : public CDefClassBase {       
public:
    float Start;                                            
    float Score;                                            
};
inline void* operator new(unsigned int, void* where) { return where; }
extern "C" void* __cdecl malloc(unsigned int size);
extern "C" void __cdecl free(void* p);
namespace std {
struct __false_type { __false_type() { } };
template <class _Tp> inline const _Tp& (max)(const _Tp& __a, const _Tp& __b) { return __a < __b ? __b : __a; }
template <class _T1, class _T2> inline void _Construct(_T1* __p, const _T2& __val) { new (__p) _T1(__val); }
template <class _Tp> inline void _Destroy(_Tp* __pointer) { __pointer->~_Tp(); }
template <class _ForwardIterator>
inline void _Destroy(_ForwardIterator __first, _ForwardIterator __last)
{
    for (; __first != __last; ++__first)
        _Destroy(&*__first);
}
#pragma auto_inline(off)
template <class _InputIter, class _ForwardIter>
__declspec(noinline) _ForwardIter __fastcall __uninitialized_copy(_InputIter __first, _InputIter __last,
                                                                  _ForwardIter __result, const __false_type&)    
{
    _ForwardIter __cur = __result;
    for (; __first != __last; ++__first, ++__cur)
        _Construct(&*__cur, *__first);
    return __cur;
}
template <class _ForwardIter, class _Size, class _Tp>
__declspec(noinline) _ForwardIter __fastcall __uninitialized_fill_n(_ForwardIter __first, _Size __n, const _Tp& __x,
                                                                    const __false_type&)                         
{
    _ForwardIter __cur = __first;
    for (; __n > 0; --__n, ++__cur)
        _Construct(&*__cur, __x);
    return __cur;
}
#pragma auto_inline(on)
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
template <class _Tp, class _Alloc> class _Vector_base {
public:
    _Tp* _M_start;
    _Tp* _M_finish;
    _STLP_alloc_proxy<_Tp*, _Tp, _Alloc> _M_end_of_storage;
};
template <class _Tp, class _Alloc = allocator<_Tp> >
class vector : protected _Vector_base<_Tp, _Alloc> {
public:
    typedef _Tp* pointer;
    typedef unsigned int size_type;
    size_type size() const { return size_type(this->_M_finish - this->_M_start); }
    protected:
    void _M_insert_overflow(pointer __position, const _Tp& __x, const __false_type&, size_type __fill_len,
                            bool __atend = false);
    public:
protected:
    void _M_clear()
    {
        _Destroy(this->_M_start, this->_M_finish);
        this->_M_end_of_storage.deallocate(this->_M_start, this->_M_end_of_storage._M_data - this->_M_start);
    }
    void _M_set(pointer __s, pointer __f, pointer __e)
    {
        this->_M_start = __s;
        this->_M_finish = __f;
        this->_M_end_of_storage._M_data = __e;
    }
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
    if (__fill_len == 1) {
        _Construct(__new_finish, __x);
        ++__new_finish;
    }
    else
        __new_finish = __uninitialized_fill_n(__new_finish, __fill_len, __x, __false_type());
    if (!__atend)
        __new_finish = __uninitialized_copy(__position, this->_M_finish, __new_finish, __false_type());
    _M_clear();
    _M_set(__new_start, __new_finish, __new_start + __len);
}
}
template CShoveHaPennyRegionDef * __fastcall std::__uninitialized_copy<CShoveHaPennyRegionDef *, CShoveHaPennyRegionDef *>(CShoveHaPennyRegionDef *, CShoveHaPennyRegionDef *, CShoveHaPennyRegionDef *, std::__false_type const &);
