// std::__uninitialized_copy(CMapDesc* first, CMapDesc* last, CMapDesc* result, const __false_type&) -- STLport 4.6 __uninitialized_copy over the world map's CStaticMapGenerationVisibiilityInfo::CMapDesc (12-byte elements, placement copy through the out-of-line set<long> copy constructor 0x00513700)
// Leaf: ??$__uninitialized_copy@PAUCMapDesc@CStaticMapGenerationVisibiilityInfo@@PAU12@@std@@YIPAUCMapDesc@CStaticMapGenerationVisibiilityInfo@@PAU12@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00518F30, 46 bytes, __fastcall (first ecx, last edx, result and the tag reference on the stack), `ret 8`.
//   Retail bytes (unchanged from the landed stand-in): push ebx ; push esi ; mov ebx,edx ; mov esi,ecx ; cmp esi,ebx ; push edi ; mov edi,[esp+10h] ; je E ; L: test edi,edi ; je S ; push esi ; mov ecx,edi ; call 0x00513700 ; S: add esi,12 ; add edi,12 ; cmp esi,ebx ; jne L ; E: mov eax,edi ; pop edi ; pop esi ; pop ebx ; ret 8
// Identity (NFB14 mapdesc, acctB_b12a17 + R-NFB13-3): called only from vector<CMapDesc>'s _M_insert_overflow 0x0051C470 (head and tail copies) and _M_fill_insert 0x0051C920 (the raw-storage tail copy); the element is
//   CStaticMapGenerationVisibiilityInfo::CMapDesc = { set<long> VisibleMaps } (Ego_r.pdb layout; both PDB sets instantiate vector<CMapDesc>, no PDB set has a
//   vector of set<long>). Was the made-up UninitCopy_CElement12_00513700_00518f30.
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
template <class _InputIter, class _ForwardIter>
_ForwardIter __fastcall __uninitialized_copy(_InputIter __first, _InputIter __last, _ForwardIter __result, const __false_type&)
{
    _ForwardIter __cur = __result;
    for (; __first != __last; ++__first, ++__cur)
        _Construct(&*__cur, *__first);
    return __cur;
}
}
class CStaticMapGenerationVisibiilityInfo {                // Ego_r.pdb: Maps +0x00, SeaBodies +0x10, EstimatedMaxCameraHeightAboveLandscape +0x20
public:
    struct CMapDesc {                                      // Ego_r.pdb / FableWin.pdb: 12 bytes, one member (spelling `Visibiility`: both PDB sets)
        std::set<long> VisibleMaps;                        // +0x00
    };
};
typedef CStaticMapGenerationVisibiilityInfo::CMapDesc TMapDesc_00518f30;
template TMapDesc_00518f30* __fastcall std::__uninitialized_copy<TMapDesc_00518f30*, TMapDesc_00518f30*>(TMapDesc_00518f30*, TMapDesc_00518f30*, TMapDesc_00518f30*, const std::__false_type&);