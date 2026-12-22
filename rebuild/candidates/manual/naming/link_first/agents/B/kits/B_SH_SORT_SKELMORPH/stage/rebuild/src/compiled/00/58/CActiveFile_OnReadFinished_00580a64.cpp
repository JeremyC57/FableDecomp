// std::_Rb_tree<CCharString, pair<const CCharString, CTCHeroStats::MirroredCriminalStatus>, ..>::~_Rb_tree() -- clear (out of line 0x0058060D), then free the header node
// Leaf: ??1?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@UMirroredCriminalStatus@CTCHeroStats@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@UMirroredCriminalStatus@CTCHeroStats@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@UMirroredCriminalStatus@CTCHeroStats@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00580A64, 23 bytes, thiscall; size TU
// Identity: ~CTCHeroStats 0x005814E5 destroys OutstandingCrimes (+0x0C, the class's only map) through it.
// B_SH_SORT_SKELMORPH (2026-12-22): was a cdecl stand-in. Bytes unchanged.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_DESTROY_FASTCALL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_SERIALISE
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/CTCHeroStats.h"
namespace std {
template _Rb_tree<CCharString, pair<const CCharString, CTCHeroStats::MirroredCriminalStatus>, _Select1st<pair<const CCharString, CTCHeroStats::MirroredCriminalStatus> >, less<CCharString>, allocator<pair<const CCharString, CTCHeroStats::MirroredCriminalStatus> > >::~_Rb_tree();
}
