// std::uninitialized_fill_n(CMapDesc* first, unsigned int n, const CMapDesc& x) -- STLport 4.6 uninitialized_fill_n over the world map's CStaticMapGenerationVisibiilityInfo::CMapDesc (12-byte elements, placement copy through the out-of-line set<long> copy constructor 0x00513700)
// Leaf: ??$uninitialized_fill_n@PAUCMapDesc@CStaticMapGenerationVisibiilityInfo@@IU12@@std@@YIPAUCMapDesc@CStaticMapGenerationVisibiilityInfo@@PAU12@IABU12@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00518F80, 42 bytes, __fastcall (first ecx, n edx, the value reference on the stack), `ret 4`.
//   Retail bytes (unchanged from the landed stand-in): test edx,edx ; push esi ; mov esi,ecx ; jbe E ; push edi ; mov edi,edx ; L: test esi,esi ; je S ; push [value] ; mov ecx,esi ; call 0x00513700 ; S: add esi,0xc ; dec edi ; jne L ; pop edi ; E: mov eax,esi ; pop esi ; ret 4
// Identity (NFB14 mapdesc, acctB_b12a17 + R-NFB13-3): called only from vector<CMapDesc>'s _M_fill_insert 0x0051C920; the element is
//   CStaticMapGenerationVisibiilityInfo::CMapDesc = { set<long> VisibleMaps } (Ego_r.pdb layout; both PDB sets instantiate vector<CMapDesc>, no PDB set has a
//   vector of set<long>). Was the made-up UninitFillN_CElement12_00513700_00518f80.
// Shape: placement new's null test on the destination; the implicit CMapDesc copy constructor expands to the out-of-line set copy 0x00513700.
#include <new>
namespace std {
struct __false_type { __false_type() { } };
template <class _Tp> class allocator { };
template <class _Tp> struct less { };
template <class _Tp> struct _Identity { };
template <class _Key, class _Value, class _KeyOfValue, class _Compare, class _Alloc>
class _Rb_tree {                                           // 12 bytes
public:
    void* _M_header;                                      // +0x00
    unsigned int _M_node_count;                           // +0x04
    _Compare _M_key_compare;                              // +0x08
};
template <class _Key, class _Compare = less<_Key>, class _Alloc = allocator<_Key> >
class set {
public:
    _Rb_tree<_Key, _Key, _Identity<_Key>, _Compare, _Alloc> _M_t;   // +0x00
    set(const set& __x);                                  // 0x00513700
};
template <class _T1, class _T2> inline void _Construct(_T1* __p, const _T2& __val) { new (__p) _T1(__val); }
template <class _ForwardIter, class _Size, class _Tp>
inline _ForwardIter __fastcall __uninitialized_fill_n(_ForwardIter __first, _Size __n, const _Tp& __x, const __false_type&)
{
    _ForwardIter __cur = __first;
    for (; __n > 0; --__n, ++__cur)
        _Construct(&*__cur, __x);
    return __cur;
}
template <class _ForwardIter, class _Size, class _Tp>
_ForwardIter __fastcall uninitialized_fill_n(_ForwardIter __first, _Size __n, const _Tp& __x)
{
    return __uninitialized_fill_n(__first, __n, __x, __false_type());
}
}
class CStaticMapGenerationVisibiilityInfo {                // Ego_r.pdb: Maps +0x00, SeaBodies +0x10, EstimatedMaxCameraHeightAboveLandscape +0x20
public:
    struct CMapDesc {                                      // Ego_r.pdb / FableWin.pdb: 12 bytes, one member (spelling `Visibiility`: both PDB sets)
        std::set<long> VisibleMaps;                        // +0x00
    };
};
typedef CStaticMapGenerationVisibiilityInfo::CMapDesc TMapDesc_00518f80;
template TMapDesc_00518f80* __fastcall std::uninitialized_fill_n<TMapDesc_00518f80*, unsigned int, TMapDesc_00518f80>(TMapDesc_00518f80*, unsigned int, const TMapDesc_00518f80&);