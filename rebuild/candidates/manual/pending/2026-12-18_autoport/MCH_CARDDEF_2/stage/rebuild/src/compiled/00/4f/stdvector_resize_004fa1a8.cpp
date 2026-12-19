// std::vector::resize(size_type __new_size, const _Tp& __x) -- (vector<CCardDef >) STLport resize: erase the surplus [begin() + n, end()) when shrinking, else insert n - size() copies of x at the end
// Leaf: ?resize@?$vector@VCCardDef@@V?$allocator@VCCardDef@@@std@@@std@@QAEXIABVCCardDef@@@Z
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004FA1A8, 72 bytes (size-optimised TU), thiscall, `ret 8`.
// Identity (proven): std::vector<CCardDef >::resize(size_type, const CCardDef&); evidence: its only caller is CPersistContext::TransferVectorOfSubComponents<CCardDef> 0x004FA0A9 (site 0x004FA174) of CTavernGameCardBaseDef::Transfer 0x004F9A90 on this+0x78 (Ego_r.pdb CardPack +0x7C, vector<CCardDef>); its erase is the J068 row 0x004FA1F0, vector<CCardDef>::erase
// Label: the manifest's "push_back" is a behavioural / propagated label; this row is vector<CCardDef >::resize(n, x) (family J069: five 72-byte bodies, each its own element).
// Callees: erase(iterator, iterator) 0x004FA1F0 (the J068 row vector<CCardDef>::erase), _M_fill_insert(iterator, size_type, const CCardDef&) 0x004FA277 (both out of line, thiscall).
// Shape: STLport 4.6 vector.h `resize` verbatim with insert(pos, n, x) inlined to _M_fill_insert; size() is the exact
//   pointer difference (`idiv 0x44`, the divisor loaded by push/pop under /Os) and is recomputed on the insert path.
// Element: CCardDef, 0x44 bytes (vtable 0x01243A44 slot 20; base CParentDefClassBase, retail = Ego_r.pdb - 4)
#pragma optimize("s", on)
// MCH_CARDDEF_2 (2026-12-19): erase(first, last) is declared only (the existing shared opt-in of stlport/fable_containers.h; precedent chunk 773,
// row 0x00671600). Retail's resize calls vector<CCardDef>::erase 0x004FA1F0 out of line (call at 0x004FA1C9), and the size unit never calls
// CCardDef::operator=: erase calls __copy_ptrs 0x004FA22C, which expands the assignment (call 0x00431ED0, then the two longs). With the inline
// erase body visible this object carried its own pick-any erase / __copy / CCardDef::operator= (33 bytes; the home 0x007D79C0 is 63) copies.
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
// Header port (MCH_CARDDEF_2, strict header policy at the regrade): the local CDefString and CCardDef models replaced by the shared
// engine/CDefString.h and engine/CCardDef.h, with the def opt-ins of the home 0x007D79C0. The Layout lines below are the landed row's and
// describe the pre-port body (the shared headers supply those models now).
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
// MCH_CARDDEF_2 (2026-12-19): erase(first, last) is declared only (the existing shared opt-in of stlport/fable_containers.h; precedent chunk 773,
// row 0x00671600). Retail's resize calls vector<CCardDef>::erase 0x004FA1F0 out of line (call at 0x004FA1C9), and the size unit never calls
// CCardDef::operator=: erase calls __copy_ptrs 0x004FA22C, which expands the assignment (call 0x00431ED0, then the two longs). With the inline
// erase body visible this object carried its own pick-any erase / __copy / CCardDef::operator= (33 bytes; the home 0x007D79C0 is 63) copies.
// Layout: the def chain is the retail one from the shared headers (FABLE_RETAIL_DEF_CLASS_BASE opt-in:
//   CParentDefClassBase : CDefClassBase : CDefPointeeBase : CResource : CIVCountedPointeeBase, vtable 0x01230CBC,
//   0x39 bytes packed; ctor 0x00430370, ~CParentDefClassBase 0x00430300, copy 0x0046EE98, operator= 0x00431ED0);
//   FABLE_PDCB_TYPED_MEMBERS: InstantiationName / SubDefInfoMap are typed with this row's CDefString / CVectorMap.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CVECTORMAP_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_PDCB_IMPLICIT_ASSIGN
#define FABLE_PDCB_TYPED_MEMBERS
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/CCardDef.h"
namespace std {
template void vector<CCardDef >::resize(unsigned int, const CCardDef&);
}
