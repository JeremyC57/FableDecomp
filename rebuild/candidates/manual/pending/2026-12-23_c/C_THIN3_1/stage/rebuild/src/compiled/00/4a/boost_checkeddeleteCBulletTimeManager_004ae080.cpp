// boost::checked_delete<CBulletTimeManager>(CBulletTimeManager* x) -- the scoped_ptr<CBulletTimeManager> deleter: destroy the bullet-time manager (its map<void*, CBulletTimeInfo> cleared and its header node freed) and free it
// Flags: /Gr
// Leaf: ??$checked_delete@VCBulletTimeManager@@@boost@@YIXPAVCBulletTimeManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004AE080, 79 bytes (80 with padding), plain `ret` (__fastcall x in ecx).
// Identity: FableWin.pdb `??$checked_delete@VCBulletTimeManager@@@boost@@YIXPAVCBulletTimeManager@@@Z`; callers are
//   scoped_ptr<CBulletTimeManager>::~scoped_ptr 0x004AE160 (`mov ecx,[ecx] ; jmp`) and ::reset 0x004AE170, and CWorld
//   at its PBulletTimeManager member +0x68 (0x004A6CAD, and 0x004A73BA right after `new CBulletTimeManager` 0x004C60F0).
// Callees: _Rb_tree<void*, pair<void* const, CBulletTimeInfo>, _Select1st, less<void*> >::_M_erase 0x004AA650, free
//   0x00BFEA14 (the header node, STLport malloc allocator), operator delete 0x00BFE9BC.
// Layout: Ego_r.pdb CBulletTimeManager: map<void*, CBulletTimeInfo> BulletTimeInfoMap +0 (12 bytes in retail STLport),
//   then Override, UseDefaultMultiplier, LastStrikeActionTick, World, PlayerManager; CBulletTimeInfo {Multiplier,
//   SoundPitch}. No vtable; the destructor is implicit.
// Shape: boost `delete x;` (null-tested) with the implicit ~CBulletTimeManager inlined: STLport ~_Rb_tree = clear()
//   then ~_Rb_tree_base's `_M_header.deallocate(header, 1)` (`if (p) free(p)`), as the CGameTimeManager twin 0x004ADD30.
// Label correction: catalogued as `LTextTreeWalkThrough_DestroyPtr`; the real routine is
//   boost::checked_delete<CBulletTimeManager>.
#define FABLE_RETAIL_CBULLETTIMEMANAGER
#define FABLE_RETAIL_CBULLETTIMEMANAGER_INTERPOLATE
#define FABLE_RETAIL_STLP_MAP_EMPTY
#define FABLE_RETAIL_STLP_SET_EMPTY
#include "engine/CBulletTimeManager.h"

namespace boost {
template <class T> inline void checked_delete(T* x)
{
    typedef char type_must_be_complete[sizeof(T) ? 1 : -1];
    (void)sizeof(type_must_be_complete);
    delete x;
}
}

template void boost::checked_delete<CBulletTimeManager>(CBulletTimeManager*);