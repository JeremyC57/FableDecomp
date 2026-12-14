// std::list::_M_insert_dispatch(iterator pos, const_iterator first, const_iterator last, const __false_type&) -- STLport range insert for a list of counted region-connection pointers: copy every pointer of [first, last) into a new node (count bumped) linked in before pos
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pCount->Info are the header CCountedPointer's (same offsets); the local SCountBlock (= CCPPointerInfo) members m_references->RefCount, m_pfnDestroy->DeleteFunc, m_pObject->Data are the header CCPPointerInfo's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A80E90, 78 bytes (+ int3 padding to 80), thiscall `ret 10h` (this never read: the
//   node allocator is malloc). pos, first and last are one-word iterators by value, then the __false_type reference.
// Callers: list<CCountedPointer<CNavRegionConnection> >::insert(pos, first, last) 0x00A81B80, the list copy ctor 0x00A82590,
//   the CNavRegion copy (0x00A83100 area: RegionID +0, this list +4, MostRecentSearchID +8, as in the CNavRegion ctor
//   0x00A78680) and the CNavQuadTree region build at 0x00A7A3B4.
// Identity: element = CNavRegion::Connections (Ego_r.pdb list<CCountedPointer<CNavRegionConnection> >); 0x10-byte node =
//   both links + the 8-byte counted pointer. Catalog "List_InsertCopy_Range" is descriptive.
// Shape: STLport 4.6 `for (; first != last; ++first) insert(pos, *first);` with insert and _M_create_node inline
//   (allocate(1) = malloc(0x10), `_Construct(&p->_M_data, x)` = placement new with the null test, CCountedPointer copy:
//   both words, `test ; je ; inc [count]`), then the link with the neighbours cached. No /EHsc: no unwind.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00a80e90 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$_M_insert_dispatch@U?$_List_iterator@V?$CCountedPointer@VCNavRegionConnection@@@@U?$_Const_traits@V?$CCountedPointer@VCNavRegionConnection@@@@@std@@@std@@@?$list@V?$CCountedPointer@VCNavRegionConnection@@@@V?$allocator@V?$CCountedPointer@VCNavRegionConnection@@@@@std@@@std@@QAEXU?$_List_iterator@V?$CCountedPointer@VCNavRegionConnection@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCNavRegionConnection@@@@@std@@@1@U?$_List_iterator@V?$CCountedPointer@VCNavRegionConnection@@@@U?$_Const_traits@V?$CCountedPointer@VCNavRegionConnection@@@@@std@@@1@1ABU__false_type@1@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_STLP_LIST
#include "engine/CNavRegion.h"

typedef std::list<CCountedPointer<CNavRegionConnection> > Connections;
template void Connections::_M_insert_dispatch(Connections::iterator, Connections::const_iterator,
    Connections::const_iterator, const std::__false_type&);
