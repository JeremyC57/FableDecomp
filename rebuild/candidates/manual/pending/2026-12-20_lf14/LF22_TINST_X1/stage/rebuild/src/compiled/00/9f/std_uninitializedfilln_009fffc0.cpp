// class CGraphicInfo * __fastcall std::uninitialized_fill_n<class CGraphicInfo *, unsigned int, class CGraphicInfo>(class CGraphicInfo *, unsigned int, class CGraphicInfo const &)
// Leaf: ??$uninitialized_fill_n@PAVCGraphicInfo@@IV1@@std@@YIPAVCGraphicInfo@@PAV1@IABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009FFFC0; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF22_TINST_X1; best evidence, one source): the retail caller 0x00A01290 () binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?__uninitialized_fill_n@N009fffc0@@YIPAUCGraphicBankRecord@1@PAU21@IABU21@@Z.
// Model: the caller 0x00A01290's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at c905c9bc81).
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
inline void* operator new(unsigned int, void* where) { return where; }
class CGraphicDataBank;
class CGraphicInfoFrame;
class CGraphicHeader {                               
public:
    unsigned short Width;                            
    unsigned short Height;                           
    unsigned short Depth;                            
    unsigned short FrameWidth;                       
    unsigned short FrameHeight;                      
    unsigned short FrameCount;                       
    long           PixelFormat;                      
    unsigned char  TransparencyType;                 
    unsigned char  MipmapLevels;                     
    unsigned char  IsFlatAnimatedGraphic : 1;        
    unsigned long  FrameDataSize;                    
    unsigned long  CompressedMipmapSizes[1];         
};
enum ETextureType { TEXTURE_TYPE_NONE };
class CGraphicInfo {                                 
public:
    CGraphicHeader     Header;                       
    ETextureType       TextureType;                  
    CGraphicDataBank*  Bank;                         
    long               Index;                        
    CGraphicInfoFrame* Frames;                       
    ~CGraphicInfo() { Bank = 0; Frames = 0; }
};
namespace std {
struct __false_type { __false_type() {} };
template <class _Tp> class allocator {
public:
    allocator() {}
};
template <class _Value, class _Alloc> class _STLP_alloc_proxy : public _Alloc {
public:
    _Value _M_data;
    _STLP_alloc_proxy(const _Alloc& __a, _Value __p) : _Alloc(__a), _M_data(__p) {}
};
template <class _T1, class _T2> inline void _Construct(_T1* __p, const _T2& __val) { new (__p) _T1(__val); }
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
template <class _BidirectionalIter1, class _BidirectionalIter2>
__declspec(noinline) _BidirectionalIter2 __fastcall __copy_backward_ptrs(_BidirectionalIter1 __first, _BidirectionalIter1 __last,
                                                                         _BidirectionalIter2 __result, const __false_type&)
{                                                                                  
    for (int __n = __last - __first; __n > 0; --__n)
        *--__result = *--__last;
    return __result;
}
template <class _ForwardIter, class _Tp>
__declspec(noinline) void __fastcall fill(_ForwardIter __first, _ForwardIter __last, const _Tp& __val)
{                                                                                  
    for (; __first != __last; ++__first)
        *__first = __val;
}
template <class _ForwardIter, class _Size, class _Tp>
__declspec(noinline) _ForwardIter __fastcall uninitialized_fill_n(_ForwardIter __first, _Size __n, const _Tp& __x)
{                                                                                  
    _ForwardIter __cur = __first;
    for (; __n > 0; --__n, ++__cur)
        _Construct(&*__cur, __x);
    return __cur;
}
#pragma auto_inline(on)
template <class _Tp, class _Alloc> class _Vector_base {
public:
    _Tp* _M_start;                                           
    _Tp* _M_finish;                                          
    _STLP_alloc_proxy<_Tp*, _Alloc> _M_end_of_storage;       
};
template <class _Tp, class _Alloc = allocator<_Tp> > class vector : public _Vector_base<_Tp, _Alloc> {
public:
    typedef unsigned int size_type;
    typedef _Tp* pointer;
    typedef _Tp* iterator;
    typedef __false_type _IsPODType;
    typedef __false_type _TrivialAss;
    protected:
    void _M_insert_overflow(pointer __position, const _Tp& __x, const __false_type&, size_type __fill_len,
                            bool __atend = false);                                 
    public:
    void _M_fill_insert(iterator __position, size_type __n, const _Tp& __x);
};
template <class _Tp, class _Alloc>
void vector<_Tp, _Alloc>::_M_fill_insert(iterator __position, size_type __n, const _Tp& __x)
{
    if (__n != 0) {
        if (size_type(this->_M_end_of_storage._M_data - this->_M_finish) >= __n) {
            _Tp __x_copy = __x;
            const size_type __elems_after = this->_M_finish - __position;
            pointer __old_finish = this->_M_finish;
            if (__elems_after > __n) {
                __uninitialized_copy(this->_M_finish - __n, this->_M_finish, this->_M_finish, _IsPODType());
                this->_M_finish += __n;
                __copy_backward_ptrs(__position, __old_finish - __n, __old_finish, _TrivialAss());
                fill(__position, __position + __n, __x_copy);
            } else {
                uninitialized_fill_n(this->_M_finish, __n - __elems_after, __x_copy);
                this->_M_finish += __n - __elems_after;
                __uninitialized_copy(__position, __old_finish, this->_M_finish, _IsPODType());
                this->_M_finish += __elems_after;
                fill(__position, __old_finish, __x_copy);
            }
        } else
            _M_insert_overflow(__position, __x, _IsPODType(), __n);
    }
}
}

template CGraphicInfo * __fastcall std::uninitialized_fill_n<CGraphicInfo *, unsigned int, CGraphicInfo>(CGraphicInfo *, unsigned int, CGraphicInfo const &);
