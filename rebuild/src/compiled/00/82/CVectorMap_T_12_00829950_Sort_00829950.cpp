// CVectorMap<long, CCountedPointer<CRegionConnectionNode>, CKeyPairCompareLess<long, CCountedPointer<CRegionConnectionNode> > >::Sort() -- CRegionConnectionGraph's node map: std::sort over [begin, end) with the stored Compare (+0x0C), then Dirty (+0x0D) cleared
// Leaf: ?Sort@?$CVectorMap@JV?$CCountedPointer@VCRegionConnectionNode@@@@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCRegionConnectionNode@@@@@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00829950, 25 bytes, thiscall, plain ret; calls std::sort<pair<long, CCountedPointer<CRegionConnectionNode> >*,
//   CKeyPairCompareLess<..> > 0x008298F0 (__fastcall, the comparator pushed). No retail caller (an unreferenced COMDAT).
// Identity: FableWin.pdb ?Sort@?$CVectorMap@JV?$CCountedPointer@VCRegionConnectionNode@@@@V?$CKeyPairCompareLess@..@@@@QAEXXZ (0x027DC7D0;
//   one PDB: Ego_r.pdb has no CRegionConnectionNode instance) and the body: no Dirty test (sort, then `mov byte ptr [esi+0Dh],0`), the
//   engine/CVectorMap.h FABLE_RETAIL_CVECTORMAP_SORT Sort text; the 25 bytes equal the landed NF180 Sort 0x00CB77E0 but for the call
//   displacement. The Dirty-tested twin 0x00829970 is Update (FableWin 0x027DB9B0), so this address is Sort, not Update (B's
//   acctB_b12b13 note named Update; RULINGS_NEEDED R-NFB12-1).
// Naming (NFB12 sort829): was the stand-in CVectorMap_T_12_00829950::Sort calling a made-up SetGuiBoolValue (fistp2 label); now the member
//   on the shared headers, so the sort call binds the STLport spelling the self row 0x008298F0 defines.
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_SORT
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CVectorMap.h"
class CRegionConnectionNode;
template void CVectorMap<long, CCountedPointer<CRegionConnectionNode>, CKeyPairCompareLess<long, CCountedPointer<CRegionConnectionNode> > >::Sort();
