// CVectorMap<long, CCountedPointer<CRegionConnectionNode>, CKeyPairCompareLess<long, CCountedPointer<CRegionConnectionNode> > >::Update() -- CRegionConnectionGraph's node map: when Dirty (+0x0D) is set, Sort expanded in place: std::sort over [begin, end) with Compare (+0x0C), then Dirty cleared
// Leaf: ?Update@?$CVectorMap@JV?$CCountedPointer@VCRegionConnectionNode@@@@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCRegionConnectionNode@@@@@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00829970, 32 bytes, thiscall, plain ret; calls std::sort<pair<long, CCountedPointer<CRegionConnectionNode> >*,
//   CKeyPairCompareLess<..> > 0x008298F0 (__fastcall, the comparator pushed). No retail caller (an unreferenced COMDAT; InitialiseGraph
//   0x00828710 expands its Update).
// Identity: FableWin.pdb ?Update@?$CVectorMap@JV?$CCountedPointer@VCRegionConnectionNode@@@@V?$CKeyPairCompareLess@..@@@@QAEXXZ (0x027DB9B0;
//   one PDB: Ego_r.pdb has no CRegionConnectionNode instance) and the body: the Dirty test, then the Sort text (the engine/CVectorMap.h
//   FABLE_RETAIL_CVECTORMAP_SORT Update); the 32 bytes equal the landed NF180 Update 0x00CB7800 but for the call displacement; the element
//   is pair<long, CCountedPointer<CRegionConnectionNode> > by the sort callee 0x008298F0.
// Naming (NFB12 sort829): was the free stand-in ?OnInitialActivate@@YIXPAVCTCVillage@@@Z over a made-up CTCVillage / InnerActivate_008298f0
//   model (propagated label, manifest CVectorMap_SortIfDirty_00829970); now the member on the shared headers, so the sort call binds the
//   STLport spelling the self row 0x008298F0 defines.
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_SORT
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CVectorMap.h"
class CRegionConnectionNode;
template void CVectorMap<long, CCountedPointer<CRegionConnectionNode>, CKeyPairCompareLess<long, CCountedPointer<CRegionConnectionNode> > >::Update();
