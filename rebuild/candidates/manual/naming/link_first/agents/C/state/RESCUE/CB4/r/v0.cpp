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
struct SBlendsBase {
    CCompositeBlendDesc* _M_start; CCompositeBlendDesc* _M_finish; CCompositeBlendDesc* _M_end;
    SBlendsBase(unsigned int n) : _M_start(0), _M_finish(0), _M_end(0)
    {
        _M_start = n != 0 ? (CCompositeBlendDesc*)malloc(n * sizeof(CCompositeBlendDesc)) : 0;
        _M_finish = _M_start;
        _M_end = _M_start + n;
    }
};
struct SBlends : SBlendsBase {
    SBlends(const SBlends& x) : SBlendsBase((unsigned int)(x._M_finish - x._M_start))
    { _M_finish = std::__uninitialized_copy((const CCompositeBlendDesc*)x._M_start, (const CCompositeBlendDesc*)x._M_finish, _M_start, std::__false_type()); }
};
struct SDecal { long OriginalTextureIndex; long DecalID; SBlends OverlaidBlends; };
}
namespace std {
#pragma auto_inline(off)
template<> __declspec(noinline) inline CEngineTextureDecal* __fastcall __uninitialized_copy(CEngineTextureDecal* first, CEngineTextureDecal* last, CEngineTextureDecal* result, const __false_type&)   // 0x0070AA50
{ CEngineTextureDecal* cur = result; for (; first != last; ++first, ++cur) new ((SDecal*)&*cur) SDecal((const SDecal&)*first); return cur; }
template<> __declspec(noinline) inline CEngineTextureDecal* __fastcall __uninitialized_fill_n(CEngineTextureDecal* first, unsigned int n, const CEngineTextureDecal& x, const __false_type&)   // 0x0070AAF0
{ CEngineTextureDecal* cur = first; for (; n > 0; --n, ++cur) new ((SDecal*)&*cur) SDecal((const SDecal&)x); return cur; }
#pragma auto_inline(on)
}
template void std::vector<CEngineTextureDecal>::_M_insert_overflow(CEngineTextureDecal*, const CEngineTextureDecal&, const std::__false_type&, unsigned int, bool);
