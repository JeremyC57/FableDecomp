// std::__unguarded_insertion_sort_aux<pair<long, CCountedPointer<CRegionConnectionNode> >*, pair<long, CCountedPointer<CRegionConnectionNode> >, CKeyPairCompareLess<long, CCountedPointer<CRegionConnectionNode> > >(...) -- unguarded linear insert of each element of [first, last)
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe @ 0x00448910, 62 bytes, __fastcall (first ecx, last edx; the unused T* and the 4-byte comparator on the
// stack, `ret 8`); callers 0x00448B27, 0x004493E5 (the final-insertion-sort code). For each i: copy *i by value (key, then
// the counted pointer Data/Info with ++Info->RefCount) and call __unguarded_linear_insert(i, copy, comp) (0x00448520,
// which compares only the long key: `val.first < (i-1)->first`).
// Catalog label std::_Copy_impl<CNavigationPosition*, CNavigationPosition*> is wrong. The element is a 12-byte
// pair<long, CCountedPointer<X> >; X = CRegionConnectionNode follows the neighbouring
// _Destroy_range<pair<long, CCountedPointer<CRegionConnectionNode> > > instance at 0x004488B0 (same element shape); the
// key-only comparator is modelled as the engine's CKeyPairCompareLess.
// Shape: /O2 (16-aligned entry, `nop` loop-head pad).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00446ef0/respell/00448910 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$__unguarded_insertion_sort_aux@PAU?$pair@W4EGameAction@@V?$CCountedPointer@$$CBVCInputTypeBase@@@@@std@@U12@V?$CKeyPairCompareLess@W4EGameAction@@V?$CCountedPointer@$$CBVCInputTypeBase@@@@@@@std@@YIXPAU?$pair@W4EGameAction@@V?$CCountedPointer@$$CBVCInputTypeBase@@@@@0@00V?$CKeyPairCompareLess@W4EGameAction@@V?$CCountedPointer@$$CBVCInputTypeBase@@@@@@@Z
// Flags: /Gr
#define FABLE_RETAIL_STLP_UNGUARDED_INSERTION_SORT_AUX_BODY
#define FABLE_RETAIL_EXPRESSION_FRAME
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_SORT_FASTCALL
class CEnginePrimitivePrepareInfo;
#include "engine/CGamePlayerInterface.h"
typedef std::pair<EGameAction,CCountedPointer<const CInputTypeBase> > Entry;
typedef CKeyPairCompareLess<EGameAction,CCountedPointer<const CInputTypeBase> > Order;
template void __fastcall std::__unguarded_insertion_sort_aux(Entry*,Entry*,Entry*,Order);
