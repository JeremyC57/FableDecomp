// class CTCHeroAttachableAppearanceModifiers::CModifierGraphic * __fastcall std::__uninitialized_copy<class CTCHeroAttachableAppearanceModifiers::CModifierGraphic>(class CTCHeroAttachableAppearanceModif
// Leaf: ??$__uninitialized_copy@VCModifierGraphic@CTCHeroAttachableAppearanceModifiers@@@std@@YIPAVCModifierGraphic@CTCHeroAttachableAppearanceModifiers@@PBV12@0PAV12@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00708B60; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_B1; best evidence, one source): the retail caller 0x00709840 () binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ??$__uninitialized_copy@PAVCModifierGraphic@CTCHeroAttachableAppearanceModifiers@@PAV12@@std@@YIPAVCModifierGr....
// Model: the caller 0x00709840's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
extern "C" void* __cdecl malloc(unsigned int size);
extern "C" void __cdecl free(void* block);
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
class CDefCountedBase {                         
public:
    virtual void v00();
    virtual void Release();                     
    unsigned long RefCount;                     
};
template<class T> class CDefPointer {           
public:
    CDefCountedBase* Object;                    
    CDefPointer(const CDefPointer& other) : Object(other.Object)
    {
        if (Object)
            ++Object->RefCount;
    }
    ~CDefPointer()
    {
        if (Object) {
            if (--Object->RefCount == 0)
                Object->Release();
            Object = 0;
        }
    }
};
class CTextureReplacementDef;
namespace CTCHeroAttachableAppearanceModifiers {
class CModifierGraphic {                        
public:
    CDefPointer<const CTextureReplacementDef> PTextureReplacement;    
    long  BankIndex;                            
    float RenderSizeX;                          
};
}
namespace std {
struct __false_type { __false_type() {} };
template<class T> inline const T& (max)(const T& a, const T& b) { return a < b ? b : a; }
template<class T1, class T2> inline void _Construct(T1* p, const T2& value) { new (p) T1(value); }
template<class T> class allocator {
public:
    allocator() {}
    T* allocate(unsigned int n) { return n != 0 ? (T*)malloc(n * sizeof(T)) : 0; }
    void deallocate(T* p, unsigned int) { if (p) free(p); }
};
#pragma auto_inline(off)
template<class T> __declspec(noinline) T* __fastcall __uninitialized_copy(const T* first, const T* last, T* result, const __false_type&)
{
    for (; first != last; ++first, ++result)
        _Construct(result, *first);
    return result;
}
template<class T> __declspec(noinline) T* __fastcall __uninitialized_fill_n(T* first, unsigned int n, const T& x, const __false_type&)
{
    for (; n > 0; --n, ++first)
        _Construct(first, x);
    return first;
}
template<class T> __declspec(noinline) void __fastcall __destroy_aux(T* first, T* last, const __false_type&)
{
    for (; first != last; ++first)
        first->~T();
}
#pragma auto_inline(on)
template<class T> inline void _Destroy(T* first, T* last) { __destroy_aux(first, last, __false_type()); }
template<class T, class Alloc = allocator<T> > class vector {
public:
    T* _M_start;                                 
    T* _M_finish;                                
    T* _M_end_of_storage;                        
    Alloc _M_alloc() const { return Alloc(); }
    unsigned int size() const { return (unsigned int)(_M_finish - _M_start); }
    void _M_clear()
    {
        _Destroy(_M_start, _M_finish);
        _M_alloc().deallocate(_M_start, (unsigned int)(_M_end_of_storage - _M_start));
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

    T* new_start = _M_alloc().allocate(len);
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
template CTCHeroAttachableAppearanceModifiers::CModifierGraphic * __fastcall std::__uninitialized_copy<CTCHeroAttachableAppearanceModifiers::CModifierGraphic>(CTCHeroAttachableAppearanceModifiers::CModifierGraphic const *, CTCHeroAttachableAppearanceModifiers::CModifierGraphic const *, CTCHeroAttachableAppearanceModifiers::CModifierGraphic *, std::__false_type const &);
