#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY    // the element's blend list is copied by 0x005BB346
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CEngineTextureDecal.h"
namespace std {
template<> CCompositeBlendDesc* __fastcall __uninitialized_copy(const CCompositeBlendDesc*, const CCompositeBlendDesc*, CCompositeBlendDesc*, const __false_type&);   // 0x005BAF28
}
namespace {
template <class _Tp> struct SAlloc {
    SAlloc() {}
    SAlloc(const SAlloc&) {}
    _Tp* allocate(unsigned int __n) { return __n != 0 ? (_Tp*)malloc(__n * sizeof(_Tp)) : 0; }
};
template <class _Value, class _Alloc> struct SProxy : _Alloc {
    _Value _M_data;
    SProxy(const _Alloc& __a, _Value __p) : _Alloc(__a), _M_data(__p) {}
};
template <class _Tp> struct SBase {
    _Tp* _M_start;
    _Tp* _M_finish;
    SProxy<_Tp*, SAlloc<_Tp> > _M_end_of_storage;
    SBase(unsigned int __n, const SAlloc<_Tp>& __a) : _M_start(0), _M_finish(0), _M_end_of_storage(__a, 0)
    {
        _M_start = _M_end_of_storage.allocate(__n);
        _M_finish = _M_start;
        _M_end_of_storage._M_data = _M_start + __n;
    }
};
template <class _Tp> struct SVec : SBase<_Tp> {
    unsigned int size() const { return (unsigned int)(this->_M_finish - this->_M_start); }
    SAlloc<_Tp> get_allocator() const { return SAlloc<_Tp>(); }
    SVec(const SVec& __x) : SBase<_Tp>(__x.size(), __x.get_allocator())
    {
        this->_M_finish = std::__uninitialized_copy((const _Tp*)__x._M_start, (const _Tp*)__x._M_finish, this->_M_start, std::__false_type());
    }
};
typedef SVec<CCompositeBlendDesc> SBlends;
struct SDecal { long OriginalTextureIndex; long DecalID; SBlends OverlaidBlends; };
}
namespace std {
#pragma auto_inline(off)
template<> __declspec(noinline) inline CEngineTextureDecal* __fastcall __uninitialized_copy(CEngineTextureDecal* first, CEngineTextureDecal* last, CEngineTextureDecal* result, const __false_type&)   // 0x0070AA50
{ CEngineTextureDecal* cur = result; for (; first != last; ++first, ++cur) _Construct((SDecal*)&*cur, (const SDecal&)*first); return cur; }
template<> __declspec(noinline) inline CEngineTextureDecal* __fastcall __uninitialized_fill_n(CEngineTextureDecal* first, unsigned int n, const CEngineTextureDecal& x, const __false_type&)   // 0x0070AAF0
{ CEngineTextureDecal* cur = first; for (; n > 0; --n, ++cur) _Construct((SDecal*)&*cur, (const SDecal&)x); return cur; }
#pragma auto_inline(on)
}
template void std::vector<CEngineTextureDecal>::_M_insert_overflow(CEngineTextureDecal*, const CEngineTextureDecal&, const std::__false_type&, unsigned int, bool);
