// CAIStateGroup_MoveGoodsBase::CAIStateGroup_MoveGoodsBase() -- base state group, no pick-up action yet, not dropping.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008FDA5D, length 26 bytes.
// Callees: CAIStateGroupBase::CAIStateGroup_WorkBase<CAIStateGroupBase>() @ 0x008FD255. Vtable 0x012898DC (rtti-vtables:
// CAIStateGroup_MoveGoodsBase).
// Shape: PickUpGoodsActionID (+0x18) = -1 is stored BEFORE the vtable store, so it is an init-list member (the
// vtable store sinks below init-list stores); DroppingGoods (+0x14) = false after it is a body assignment.
// Member names and offsets from the engine header. Pragma: `#pragma optimize("s", on)` (the `or [mem],-1` store
// is the size-optimised form of the -1 initialiser).
#define FABLE_RETAIL_CAISTATEGROUPBASE
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIStateGroup_WorkBase.h"
#pragma optimize("s", on)

struct CAIStateGroup_MoveGoodsBase : public CAIStateGroup_WorkBase<CAIStateGroupBase> {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void OnActivate();
    virtual void Cleanup();
   // vtable 0x012898DC
    bool DroppingGoods;                         // +0x14
    long PickUpGoodsActionID;                   // +0x18
    CAIStateGroup_MoveGoodsBase();
};

CAIStateGroup_MoveGoodsBase::CAIStateGroup_MoveGoodsBase()
    : CAIStateGroup_WorkBase<CAIStateGroupBase>()
    , PickUpGoodsActionID(-1)
{
    DroppingGoods = false;
}