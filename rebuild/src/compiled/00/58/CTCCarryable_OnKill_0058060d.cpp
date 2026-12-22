// std::_Rb_tree<CCharString, pair<const CCharString, CTCHeroStats::MirroredCriminalStatus>, ..>::clear() -- erase every node, then reset the header
// Leaf: ?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@UMirroredCriminalStatus@CTCHeroStats@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@UMirroredCriminalStatus@CTCHeroStats@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@UMirroredCriminalStatus@CTCHeroStats@@@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0058060D, 41 bytes, thiscall; size TU
// Identity: calls the landed _M_erase 0x0057FEFB (call 0x0058061B); called by the tree destructor 0x00580A64 of CTCHeroStats::OutstandingCrimes.
// B_SH_SORT_SKELMORPH (2026-12-22): was landed as CTCCarryable::OnKill. Bytes unchanged.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_DESTROY_FASTCALL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_SERIALISE
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/CTCHeroStats.h"
namespace std {
template void _Rb_tree<CCharString, pair<const CCharString, CTCHeroStats::MirroredCriminalStatus>, _Select1st<pair<const CCharString, CTCHeroStats::MirroredCriminalStatus> >, less<CCharString>, allocator<pair<const CCharString, CTCHeroStats::MirroredCriminalStatus> > >::clear();
}
