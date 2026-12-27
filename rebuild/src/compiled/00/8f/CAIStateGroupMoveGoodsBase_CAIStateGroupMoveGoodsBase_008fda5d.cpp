// CAIStateGroup_MoveGoodsBase::CAIStateGroup_MoveGoodsBase() -- base state group, no pick-up action yet, not dropping.
// Leaf: ??0CAIStateGroup_MoveGoodsBase@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008FDA5D, length 26 bytes. The constructor is written in Ego_r.pdb and FableWin.pdb.
// Callees: CAIStateGroupBase::CAIStateGroupBase() @ 0x008FD255, from the implicit constructor of CAIStateGroup_WorkBase<CAIStateGroupBase>. Class table 0x012898DC.
// Shape: PickUpGoodsActionID (+0x18) = -1 is stored before the class table, so it stands in the initialiser list; DroppingGoods (+0x14) = false after it is an
//   assignment in the body.
// Class (account C, 2026-12-27): on engine/CAIStateGroup_MoveGoodsBase.h, so the class table has all 14 slots of Fable.exe.
#pragma optimize("s",on)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_FILTER
#define FABLE_RETAIL_CAISTATEGROUP_MOVEGOODSBASE
#define FABLE_RETAIL_CAISTATEGROUP_MOVEGOODSBASE_ALLOC_DECLS
class CThing; enum EMovementType;   // forward declarations the base header's _FILTER branch names (MS forward enum)
#include "engine/CAIStateGroupBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CAIStateGroup_WorkBase.h"
#include "engine/CAIStateGroup_MoveGoodsBase.h"

CAIStateGroup_MoveGoodsBase::CAIStateGroup_MoveGoodsBase()
    : PickUpGoodsActionID(-1)
{
    DroppingGoods = false;
}
