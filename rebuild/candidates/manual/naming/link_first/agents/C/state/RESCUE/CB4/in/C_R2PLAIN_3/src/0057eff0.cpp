// Leaf: ?allocate@?$_STLP_alloc_proxy@PAVCHeroMarriageInfo@@V1@V?$allocator@VCHeroMarriageInfo@@@std@@@std@@QAEPAVCHeroMarriageInfo@@IPBX@Z
// Body: STLport 4.6 _alloc.h allocate: n elements of 24 bytes from malloc, null for n = 0. Callers: the vector<CHeroMarriageInfo> members 0x0057F8A7,
//   0x0058044A, 0x005806DF, which pass &_M_end_of_storage.
#pragma optimize("s", on)
extern "C" void* __cdecl malloc(unsigned int size);
#include "engine/CHeroMarriageInfo.h"
namespace std {
template <class _Tp> class allocator { };
template <class _Value, class _Tp, class _MaybeReboundAlloc>
class _STLP_alloc_proxy : public _MaybeReboundAlloc {
public:
    _Value _M_data;
    _Tp* allocate(unsigned int __n, const void* __hint = 0);
};
template <class _Value, class _Tp, class _MaybeReboundAlloc>
_Tp* _STLP_alloc_proxy<_Value, _Tp, _MaybeReboundAlloc>::allocate(unsigned int __n, const void*)
{
    return __n ? (_Tp*)malloc(__n * sizeof(_Tp)) : 0;
}
template CHeroMarriageInfo* _STLP_alloc_proxy<CHeroMarriageInfo*, CHeroMarriageInfo, allocator<CHeroMarriageInfo> >::allocate(unsigned int, const void*);
}
