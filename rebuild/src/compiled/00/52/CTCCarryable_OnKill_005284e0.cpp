// std::_Rb_tree<...>::clear() of the map<EGameAction, std::pair<C3DVector, long> > tree -- STLport 4.6 _tree.h clear(): when the tree holds nodes, _M_erase 0x00527910 on
//   the root, then the header's left / parent / right reset and the count zeroed
// Leaf: ?clear@?$_Rb_tree@W4EGameAction@@U?$pair@$$CBW4EGameAction@@U?$pair@VC3DVector@@J@std@@@std@@U?$_Select1st@U?$pair@$$CBW4EGameAction@@U?$pair@VC3DVector@@J@std@@@std@@@3@U?$less@W4EGameAction@@@3@V?$allocator@U?$pair@$$CBW4EGameAction@@U?$pair@VC3DVector@@J@std@@@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005284E0, 51-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (LF21, LF21_RTCLEAR_2): the tree type is the proven callee's: 0x00527910 is STLport _M_erase of map<EGameAction, std::pair<C3DVector, long> > (landed, see
//   that row). Exe call xrefs of that _M_erase hold exactly two 51-byte clear bodies, 0x005284E0 and 0x006AE460, byte-identical but the rel32
//   call displacement (no identical-code folding): the container's clear (STLport's inline forwarder to _M_t.clear(), emitted out of line
//   with the tree's body) and the tree's own _Rb_tree::clear.
// Order: VC7.1 writes a called function before its caller into the object, so the lower address 0x005284E0 is the tree's own clear and the higher one 0x006AE460 the container's
//   (two units, thing_manager.obj and tc_region_follower.obj; the later unit brings the container's clear). Trials and table: CLEAR_ORDER in the notes of the kit. The two rows had these names the other way round.
// Was the stand-in free function CTCCarryable_OnKill over a local model (group-1 collision).
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_C3DVECTOR
#include "stlport/fable_map.h"
#include "engine/C3DVector.h"
#include "engine/EGameAction.h"

template void std::_Rb_tree<EGameAction, std::pair<EGameAction const, std::pair<C3DVector, long> >, std::_Select1st<std::pair<EGameAction const, std::pair<C3DVector, long> > >, std::less<EGameAction >, std::allocator<std::pair<EGameAction const, std::pair<C3DVector, long> > > >::clear();
