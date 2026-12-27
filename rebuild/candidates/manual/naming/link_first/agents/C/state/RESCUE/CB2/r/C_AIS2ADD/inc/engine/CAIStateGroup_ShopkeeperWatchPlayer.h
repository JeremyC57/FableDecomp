#ifndef FABLE_ENGINE_CAISTATEGROUP_SHOPKEEPERWATCHPLAYER_H
#define FABLE_ENGINE_CAISTATEGROUP_SHOPKEEPERWATCHPLAYER_H
// CAIStateGroup_ShopkeeperWatchPlayer (account C, 2026-12-27): RTTI .?AVCAIStateGroup_ShopkeeperWatchPlayer@@ over CAIStateGroup_GazeAtWork,
//   class table 0x01291784. It overrides one slot of its base and has no member of its own (Ego_r.pdb and FableWin.pdb).
#include "rebuild_abi.h"
#include "engine/CAIStateGroup_GazeAtWork.h"
class CAIStateGroup_ShopkeeperWatchPlayer : public CAIStateGroup_GazeAtWork {
public:
    CAIStateGroup_ShopkeeperWatchPlayer();                                // 0x00927C00
    virtual bool IsRunnable();                                            // slot 11 0x00927C80
    static class CAIStateGroupBase* FABLE_FASTCALL Alloc();               // 0x008FE762
    // the destructor is implicit (compiler-made in the PDBs) and has no body of its own in Fable.exe: the deleting destructor 0x00927DA0 calls ~CAIStateGroup_GazeAtWork 0x00927BE0
};
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_ShopkeeperWatchPlayer) == 0x30);
#endif
