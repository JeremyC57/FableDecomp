// CUnprovenRecord_00ae6c70 * std::__uninitialized_copy<CUnprovenRecord_00ae6c70 *, CUnprovenRecord_00ae6c70 *>(CUnprovenRecord_00ae6c70 *, CUnprovenRecord_00ae6c70 *, CUnprovenRecord_00ae6c70 *, std::__false_type const &)
// Leaf: ??$__uninitialized_copy@PAVCUnprovenRecord_00ae6c70@@PAV1@@std@@YIPAVCUnprovenRecord_00ae6c70@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ae4ea0, 56 bytes, /Gr `__fastcall` (first ecx, last edx, result and the tag on the stack), `ret 8`.
// Name: the STLport 4.6 form of this body; the name of the element type is descriptive, the one of its caller 0x00AE6C70.
class CUnprovenRecord_00ae6c70 {                       // descriptive: a 12-byte record of three dwords, implicit copy
public:
    unsigned long Word0, Word1, Word2;                    // +0x00
};
inline void* operator new(unsigned int, void* __p) { return __p; }
namespace std {
struct __false_type { };
template <class _T1, class _T2> inline void _Construct(_T1* __p, const _T2& __val) { new ((void*)__p) _T1(__val); }
template <class _InputIter, class _ForwardIter>
_ForwardIter __fastcall __uninitialized_copy(_InputIter __first, _InputIter __last, _ForwardIter __result, const __false_type&)
{
    _ForwardIter __cur = __result;
    for ( ; __first != __last; ++__first, ++__cur)
        _Construct(&*__cur, *__first);
    return __cur;
}
template CUnprovenRecord_00ae6c70* __fastcall __uninitialized_copy(CUnprovenRecord_00ae6c70*, CUnprovenRecord_00ae6c70*, CUnprovenRecord_00ae6c70*, const __false_type&);
}   // namespace std
