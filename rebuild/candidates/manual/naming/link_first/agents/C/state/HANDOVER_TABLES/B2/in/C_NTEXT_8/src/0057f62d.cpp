// std::__copy_ptrs<std::pair<const CRegion*, C3DVector>*, std::pair<const CRegion*, C3DVector>*>(first, last, result, const __false_type&) -- STLport 4.6 _algobase.h: hand the range to __copy with the random-access tag
// Leaf: ??$__copy_ptrs@PAU?$pair@PBVCRegion@@VC3DVector@@@std@@PAU12@@std@@YIPAU?$pair@PBVCRegion@@VC3DVector@@@0@PAU10@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0057F62D, 21 bytes, __fastcall, `ret 8`; size-optimised unit, the tag temporary is homed at `[ebp+0Bh]`.
// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 source. Same body as the landed 0x00433D75; it calls __copy<std::pair<const CRegion*, C3DVector>*, std::pair<const CRegion*, C3DVector>*, int> 0x0057F188 (landed).
class CRegion;
class C3DVector;
#pragma optimize("s", on)
namespace std {
struct __false_type { __false_type() { } };
struct random_access_iterator_tag { random_access_iterator_tag() { } };
template <class _T1, class _T2> struct pair;
template <class _RandomAccessIter, class _OutputIter, class _Distance>
_OutputIter __fastcall __copy(_RandomAccessIter __first, _RandomAccessIter __last, _OutputIter __result, const random_access_iterator_tag&, _Distance*);   // 0x0057F188
template <class _InputIter, class _OutputIter>
_OutputIter __fastcall __copy_ptrs(_InputIter __first, _InputIter __last, _OutputIter __result, const __false_type&)
{
    return __copy(__first, __last, __result, random_access_iterator_tag(), (int*)0);
}
template std::pair<const CRegion*, C3DVector>* __fastcall __copy_ptrs<std::pair<const CRegion*, C3DVector>*, std::pair<const CRegion*, C3DVector>*>(std::pair<const CRegion*, C3DVector>*, std::pair<const CRegion*, C3DVector>*, std::pair<const CRegion*, C3DVector>*, const __false_type&);
}
