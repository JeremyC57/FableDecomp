// std::_Rb_tree<...>::clear() of the map<long, CCountedPointer<CTexture> > tree -- STLport 4.6 _tree.h clear(): when the tree holds nodes, _M_erase 0x00567980 on
//   the root, then the header's left / parent / right reset and the count zeroed
// Leaf: ?clear@?$_Rb_tree@JU?$pair@$$CBJV?$CCountedPointer@VCTexture@@@@@std@@U?$_Select1st@U?$pair@$$CBJV?$CCountedPointer@VCTexture@@@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJV?$CCountedPointer@VCTexture@@@@@std@@@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005680B0, 51-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (LF21, LF21_RTCLEAR_2): the tree type is the proven callee's: 0x00567980 is STLport _M_erase of map<long, CCountedPointer<CTexture> > (landed, see
//   that row). Exe call xrefs of that _M_erase hold exactly two 51-byte clear bodies, 0x005680B0 and 0x00568890, byte-identical but the rel32
//   call displacement (no identical-code folding): the container's clear (STLport's inline forwarder to _M_t.clear(), emitted out of line
//   with the tree's body) and the tree's own _Rb_tree::clear.
// Order: VC7.1 writes a called function before its caller into the object, so the lower address 0x005680B0 is the tree's own clear and the higher one 0x00568890 the container's
//   (both in tc_hero_online_scoreboard.obj; one unit). Trials and table: CLEAR_ORDER in the notes of the kit. The two rows had these names the other way round.
// Was the stand-in free function CTCCarryable_OnKill over a local model (group-1 collision).
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "engine/CCountedPointer.h"
class CTexture;

template void std::_Rb_tree<long, std::pair<long const, CCountedPointer<CTexture> >, std::_Select1st<std::pair<long const, CCountedPointer<CTexture> > >, std::less<long >, std::allocator<std::pair<long const, CCountedPointer<CTexture> > > >::clear();
