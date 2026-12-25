// std::vector<CEngineTextureDecal>::_M_insert_overflow(pointer pos, const CEngineTextureDecal& x, const __false_type&, size_type fill_len, bool atend) -- STLport grow-and-insert of engine texture decals: allocate old + max(old, fill_len), copy the head, construct fill_len copies, copy the tail unless appending, free the old block
// Leaf: ?_M_insert_overflow@?$vector@VCEngineTextureDecal@@V?$allocator@VCEngineTextureDecal@@@std@@@std@@IAEXPAVCEngineTextureDecal@@ABV3@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0070B240, length 218 bytes (+ int3 padding). __fastcall (this in ecx), `ret 14h`.
// Callees: malloc (CRT import thunk) @ 0x00BFEA0E, __uninitialized_copy<CEngineTextureDecal*> @ 0x0070AA50 (twice),
//          vector<CCompositeBlendDesc>::vector(const vector&) @ 0x005BB346 (the single-element construct; its manifest
//          label "std::vector::operator=" is propagated), __uninitialized_fill_n<CEngineTextureDecal*> @ 0x0070AAF0,
//          vector<CEngineTextureDecal>::_M_clear() @ 0x0070B1C0.
// Identity: the manifest label "Vector_Reallocate_RandomAppearance" is propagated. Callers: the inline push_back of
//   CTCTextureDecal::PeekEngineDecals (0x0070A6DC) and the out-of-line push_back 0x0070B350; the element is the 20-byte
//   retail CEngineTextureDecal {OriginalTextureIndex, DecalID, vector<CCompositeBlendDesc> OverlaidBlends} (`imul
//   66666667h ; sar edx,3` = divide by 20).
// Shape: STLport 4.x `_M_insert_overflow(pos, x, __false_type, fill_len, atend)` verbatim: `__old_size = size()` lives in the
//   `push ecx` word because `(max)(__old_size, __fill_len)` takes both by const reference (`lea ecx,[..] ; jb`), `allocate(len)`
//   is `len != 0 ? malloc(len * 20) : 0`, the four helper calls pass the empty __false_type temporary by reference (homed
//   in the dead `atend` byte's slot), the single-element case is the inline `_Construct` (null test, two words, the
//   out-of-line blend-list copy), then `_M_clear()` and `_M_set(new_start, new_finish, new_start + len)`.
//   The two algorithm callees are bodies of this file under auto_inline(off): with declarations only VC7.1 gives the first
//   tag temporary its own frame byte (`sub esp,8`, `lea ecx,[esp+13h]`) instead of the dead `atend` slot.
// Model: the shared headers; the element type is engine/CEngineTextureDecal.h.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY    // the element's blend list is copied by 0x005BB346
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CEngineTextureDecal.h"

// Fidelity: scaffolding -- the bodies of 0x005BAF28, 0x0070AA50 and 0x0070AAF0, so that the copies of this object are those of retail.
namespace std {
#pragma optimize("s", on)
#pragma auto_inline(off)
template<> __declspec(noinline) inline CCompositeBlendDesc* __fastcall __uninitialized_copy(const CCompositeBlendDesc* __first, const CCompositeBlendDesc* __last,
    CCompositeBlendDesc* __result, const __false_type&)   // 0x005BAF28
{
    CCompositeBlendDesc* __cur = __result;
    for (; __first != __last; ++__first, ++__cur)
        _Construct(&*__cur, *__first);
    return __cur;
}
#pragma auto_inline(on)
#pragma optimize("", on)
}

namespace {
// The element as the two algorithms copy it: there the blend list's copy constructor is expanded, while the own function calls it (0x005BB346).
struct SBlendsBase {
    CCompositeBlendDesc* _M_start;
    CCompositeBlendDesc* _M_finish;
    CCompositeBlendDesc* _M_end;
    SBlendsBase(unsigned int n) : _M_start(0), _M_finish(0), _M_end(0)
    {
        _M_start = n != 0 ? (CCompositeBlendDesc*)malloc(n * sizeof(CCompositeBlendDesc)) : 0;
        _M_finish = _M_start;
        _M_end = _M_start + n;
    }
};
struct SBlends : SBlendsBase {
    SBlends(const SBlends& x) : SBlendsBase((unsigned int)(x._M_finish - x._M_start))
    {
        _M_finish = std::__uninitialized_copy((const CCompositeBlendDesc*)x._M_start, (const CCompositeBlendDesc*)x._M_finish, _M_start, std::__false_type());
    }
};
struct SDecal {
    long OriginalTextureIndex;
    long DecalID;
    SBlends OverlaidBlends;
};
}

namespace std {
#pragma auto_inline(off)
template<> __declspec(noinline) inline CEngineTextureDecal* __fastcall __uninitialized_copy(CEngineTextureDecal* __first, CEngineTextureDecal* __last,
    CEngineTextureDecal* __result, const __false_type&)   // 0x0070AA50
{
    CEngineTextureDecal* __cur = __result;
    for (; __first != __last; ++__first, ++__cur)
        _Construct((SDecal*)&*__cur, (const SDecal&)*__first);
    return __cur;
}
template<> __declspec(noinline) inline CEngineTextureDecal* __fastcall __uninitialized_fill_n(CEngineTextureDecal* __first, unsigned int __n,
    const CEngineTextureDecal& __x, const __false_type&)   // 0x0070AAF0
{
    CEngineTextureDecal* __cur = __first;
    for (; __n > 0; --__n, ++__cur)
        _Construct((SDecal*)&*__cur, (const SDecal&)__x);
    return __cur;
}
#pragma auto_inline(on)
}

template void std::vector<CEngineTextureDecal>::_M_insert_overflow(CEngineTextureDecal*, const CEngineTextureDecal&, const std::__false_type&, unsigned int, bool);
