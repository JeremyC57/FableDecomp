// Leaf: ??$__copy@PBV?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@PAV12@H@std@@YIPAV?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@0@PBV10@0PAV10@ABUrandom_access_iterator_tag@0@PAH@Z
// _global::Copy_SListHandle04_0076ff90_00770230(const SListHandle04_0076ff90* first, const SListHandle04_0076ff90* last, SListHandle04_0076ff90* result, const random_access_iterator_tag&, int*) -- STLport __copy<SListHandle04_0076ff90*>: counted forward assignment of 4-byte handle elements, returns the advanced result
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00770230, length 53 bytes, `ret 0Ch`.
// Callees: SListHandle04_0076ff90::operator= @ 0x0076FF90.
// Shape: STLport 4.x `__copy(first, last, result, const random_access_iterator_tag&, _Distance*)` -- the signed element
// count `last - first` is computed once (sar 2 (/4)), then one out-of-line assignment per element (`push esi ; mov ecx,edi ; call`),
// both pointers stepped by 0x4; the advanced result is returned (the untouched result for an empty range).
// /Gr algorithm TU: __fastcall, first in ecx, last in edx, result + the tag reference + the null distance pointer on
// the stack (callers push `0`, `lea` of a dead slot, result).
// Label correction: the catalog's `_Copy_impl<std::pair<CCharString,CCharString>*,...>` is propagated; the element is a 4-byte record assigned by 0x0076FF90 (catalog "std::vector<CLipSyncPhoneme>::operator=", unverified); no direct callers (reached through a jump or dead).
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_LIST_ASSIGN_BODY
#define FABLE_RETAIL_STLP_LIST_DTOR_IN_LIST
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE
#define FABLE_RETAIL_STLP_LIST
#include "engine/CEnginePrimitiveWeaponTrail.h"
typedef std::list<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry> TEntries;
template <> TEntries& TEntries::operator=(const TEntries&);   // 0x0076FF90
template TEntries* __fastcall std::__copy(const TEntries*, const TEntries*, TEntries*, const std::random_access_iterator_tag&, int*);
