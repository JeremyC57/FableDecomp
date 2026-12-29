// boost::checked_delete<CGameTimeManager>(CGameTimeManager* x) -- the scoped_ptr<CGameTimeManager> deleter: destroy the game-time manager (its set<long> StopTimeIndexes cleared and its header node freed) and free it
// Flags: /Gr
// Leaf: ??$checked_delete@VCGameTimeManager@@@boost@@YIXPAVCGameTimeManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004ADD30, 84 bytes (96 with padding), plain `ret` (__fastcall x in ecx).
// Identity: FableWin.pdb `??$checked_delete@VCGameTimeManager@@@boost@@YIXPAVCGameTimeManager@@@Z`; callers are
//   scoped_ptr<CGameTimeManager>::~scoped_ptr 0x004ADEA0 (`mov ecx,[ecx] ; jmp`) and ::reset 0x004ADEB0, and CWorld
//   at its PGameTimeManager member +0x1C (0x004A6DF3, and 0x004A6F4B right after `new CGameTimeManager` 0x006BBC30).
// Callees: _Rb_tree<long, long, _Identity<long>, less<long> >::_M_erase 0x004A9CB0, free 0x00BFEA14 (the header node,
//   STLport malloc allocator), operator delete 0x00BFE9BC.
// Layout: Ego_r.pdb CGameTimeManager: World +0, GameComponent +4, Time +8, PrevTime +0xC, TimeStep +0x10, DayCount
//   +0x14, UsingVillageTime +0x18, VillageTime +0x1C, VillageDay +0x20, FastForwardingToTime +0x21,
//   TimeFastForwardingTo +0x24, SecondsLeftToFastForwardTime +0x28, set<long> StopTimeIndexes +0x2C (12 bytes in
//   retail STLport), NextStopTimeIndex +0x38. No vtable; the destructor is implicit.
// Shape: boost `delete x;` (null-tested) with the implicit ~CGameTimeManager inlined: STLport ~_Rb_tree = clear()
//   (`if (_M_node_count != 0) { _M_erase(_M_root()); leftmost = header; root = 0; rightmost = header; count = 0; }`)
//   then ~_Rb_tree_base's `_M_header.deallocate(header, 1)` (`if (p) free(p)`).
// Label correction: catalogued as `GFCheckTreeNodes`; the real routine is boost::checked_delete<CGameTimeManager>.
// Model: engine/CGameTimeManager.h; its implicit-destructor switch was made for this function.
#define FABLE_RETAIL_CGAMETIMEMANAGER_FULL
#define FABLE_RETAIL_CGAMETIMEMANAGER_IMPLICIT_DTOR
#include "engine/CGameTimeManager.h"

namespace boost {
template <class T> inline void checked_delete(T* x)
{
    typedef char type_must_be_complete[sizeof(T) ? 1 : -1];
    (void)sizeof(type_must_be_complete);
    delete x;
}
}

template void boost::checked_delete<CGameTimeManager>(CGameTimeManager*);
