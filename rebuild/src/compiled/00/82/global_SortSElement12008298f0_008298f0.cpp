// std::sort(std::pair<long, CCountedPointer<CRegionConnectionNode> >* first, std::pair<long, CCountedPointer<CRegionConnectionNode> >* last, CKeyPairCompareLess<long, CCountedPointer<CRegionConnectionNode> > comp) -- STLport sort of CRegionConnectionGraph's node map: when the range is not empty, introsort it with depth limit 2 * floor(log2(n)), then the final insertion sort
// Leaf: ??$sort@PAU?$pair@JV?$CCountedPointer@VCRegionConnectionNode@@@@@std@@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCRegionConnectionNode@@@@@@@std@@YIXPAU?$pair@JV?$CCountedPointer@VCRegionConnectionNode@@@@@0@0V?$CKeyPairCompareLess@JV?$CCountedPointer@VCRegionConnectionNode@@@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008298F0, 82 bytes, __fastcall (first in ecx, last in edx, the 4-byte comparator pushed), `ret 4`.
// Identity: STLport 4.6 _algo.c sort(first, last, comp) for the 12-byte pair<long, CCountedPointer<CRegionConnectionNode> > (n by the
//   magic divide 0x2AAAAAAB, the inline __lg loop, depth `lea eax,[ecx+ecx]`), byte-for-byte the shape of the landed NF180 sort 0x00CB7780.
//   Callers: CRegionConnectionGraph::InitialiseGraph 0x00828710 (0x00828BDF, the inline Update of GraphNodes; FableWin.pdb 0x027DB136
//   InitialiseGraph calls CVectorMap<long, CCountedPointer<CRegionConnectionNode>, ..>::Update) and the CVectorMap members Sort 0x00829950 /
//   Update 0x00829970. Callees: __introsort_loop 0x008297F0 (landed ??$__introsort_loop@...@std@@YIX...) and __final_insertion_sort
//   0x008296F0, both __fastcall and out of line.
// Naming (NFB12 sort829, account B's acctB_b12b13 line 3): was the free stand-in Sort_SElement12_008298f0 over 12-byte SElement12 blobs
//   and an SCompare functor; now the STLport instance on the shared headers (stlport/fable_containers.h FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
//   with the NF180 nested FABLE_RETAIL_STLP_SORT_FINAL_INSERTION_OUTOFLINE, engine/CCountedPointer.h, engine/CVectorMap.h), so both callee
//   relocations bind the self rows' spellings. Descriptive-by-library (STLport instances are in neither PDB; FableWin.pdb holds the
//   Dinkumware ??$sort@V?$_Vector_iterator@... of this element at 0x027DF3C0).
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#define FABLE_RETAIL_STLP_SORT_FINAL_INSERTION_OUTOFLINE
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CVectorMap.h"
class CRegionConnectionNode;
template void __fastcall std::sort(std::pair<long, CCountedPointer<CRegionConnectionNode> >*, std::pair<long, CCountedPointer<CRegionConnectionNode> >*, CKeyPairCompareLess<long, CCountedPointer<CRegionConnectionNode> >);
