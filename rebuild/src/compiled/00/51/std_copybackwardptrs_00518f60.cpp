// std::__copy_backward_ptrs(_Tp* first, _Tp* last, _Tp* result, const __false_type&) -- STLport __copy_backward_ptrs(first, last, result, __false_type): forward to the out-of-line __copy_backward with a random_access_iterator_tag and a null Distance* (std::set<unsigned long>)
// Leaf: ??$__copy_backward_ptrs@UCMapDesc@CStaticMapGenerationVisibiilityInfo@@@std@@YIPAUCMapDesc@CStaticMapGenerationVisibiilityInfo@@PAU12@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00518f60, 20 bytes, __fastcall (first in ecx, last in edx, result on the stack), `ret 8`.
// Identity (NFB14 mapdesc, acctB_b12a17 + R-NFB13-3): the element is CStaticMapGenerationVisibiilityInfo::CMapDesc = { set<long> VisibleMaps }
//   (Ego_r.pdb layout; both PDB sets instantiate vector<CMapDesc> (Ego_r resize / reserve / _Destroy_range, FableWin resize / clear / ~vector) and
//   no PDB set has a vector of set<long>; the only caller chain ends in CWorldMap::BuildStaticMapGenerationVisibilityInfo 0x00507070, whose
//   info.Maps is CArray<CMapDesc>). The element's tree is the set<long> one: erase 0x004A9CB0, _M_copy 0x005114F0, operator= 0x00512CE0.
//   Was the set<unsigned long> spelling (the set<unsigned long> vector is the particle family 0x00AE7880 / 0x00AE76E0).
// Identity (probable): its callee 0x00517430 is the 12-byte __copy_backward that vector::_M_fill_insert 0x0051C920 uses, whose element assignment 0x00512CE0 is the set<unsigned long> _Rb_tree::operator= (landed std::fill<std::set<unsigned long>*> 0x00517060 calls the same operator=); no caller (unreferenced COMDAT).
// Callee: std::__copy_backward<std::set<unsigned long>*, std::set<unsigned long>*, int> 0x00517430 (landed under the stand-in CopyBackward_CElement12_00512ce0_00517430; no binding).
// Shape (family L002): `push 0 ; lea eax,[esp+8] ; push eax ; push result ; call` -- the empty tag temporary is homed on the
//   result argument's own slot (its address is pushed, nothing is stored), ecx/edx pass through untouched.
#include <stddef.h>
namespace std {
template <class _Tp> class allocator { public: allocator() { } };
struct __false_type { __false_type() { } };
struct random_access_iterator_tag { random_access_iterator_tag() { } };
}
namespace std {
template <class _Tp> struct less { };
template <class _Key, class _Compare = less<_Key>, class _Alloc = allocator<_Key> >
class set {                                                // STLport 4.6: one 12-byte _Rb_tree
public:
    void* _M_t[3];
    set& operator=(const set& __x);                        // inline _M_t = __x._M_t (_Rb_tree::operator= 0x00512CE0)
};
}
class CStaticMapGenerationVisibiilityInfo {                // Ego_r.pdb: Maps +0x00, SeaBodies +0x10, EstimatedMaxCameraHeightAboveLandscape +0x20
public:
    struct CMapDesc {                                      // Ego_r.pdb / FableWin.pdb: 12 bytes, one member (spelling `Visibiility`: both PDB sets)
        std::set<long> VisibleMaps;                        // +0x00
    };
};
typedef CStaticMapGenerationVisibiilityInfo::CMapDesc _Elem;
namespace std {
template <class _BidirectionalIter1, class _BidirectionalIter2, class _Distance>       // 0x00517430
_BidirectionalIter2 __fastcall __copy_backward(_BidirectionalIter1 __first, _BidirectionalIter1 __last,
                                              _BidirectionalIter2 __result, const random_access_iterator_tag&, _Distance*);
template <class _Tp>
inline _Tp* __fastcall __copy_backward_ptrs(_Tp* __first, _Tp* __last, _Tp* __result, const __false_type&)
{
    return __copy_backward(__first, __last, __result, random_access_iterator_tag(), (ptrdiff_t*)0);
}
}
template _Elem* __fastcall std::__copy_backward_ptrs(_Elem*, _Elem*, _Elem*, const std::__false_type&);