// CTCUserActionPointBase::IsActionPointIndexBlocked(long index) -- whether the action-point index is in the BlockedActionPointIndexes list
// Leaf: ?IsActionPointIndexBlocked@CTCUserActionPointBase@@IAE_NJ@Z
// Retail: Fable.exe @ 0x007FEC30, 33 bytes, thiscall `ret 4`.
// Identity (proven): FableWin.pdb ?IsActionPointIndexBlocked@CTCUserActionPointBase@@IAE_NJ@Z (protected, non-const);
//   the caller 0x007FF263 is in CTCNamedUserActionPoints::GetFreeNamedActionPoint 0x007FF190 (CTCNamedUserActionPoints
//   derives from CTCUserActionPointBase, Fable.exe RTTI), and the body searches Ego_r.pdb
//   CTCUserActionPointBase::BlockedActionPointIndexes (vector<long>, Ego_r +0x1c, retail +0x18 after the 12-byte STLport
//   FreeActionPointIndexes). The non-const method makes find run over long* (__find 0x0050E540,
//   ??$__find@PAJJ@std@@YIPAJPAJ0ABJABUrandom_access_iterator_tag@0@@Z as bound). The catalog's
//   "CHitParameters::IsDivineWrathStrike" is a propagated label.
// B_SH_FIND_LONG (2026-12-22): the row-local STLport model is gone; std::find and std::vector<long> are the shared ones. Bytes unchanged.
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#define FABLE_RETAIL_STLP_VECTOR
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"

class CTCUserActionPointBase {
public:
    unsigned char _pad00[0x0c];
    std::vector<long> FreeActionPointIndexes;            // +0x0c
    std::vector<long> BlockedActionPointIndexes;         // +0x18
protected:
    bool IsActionPointIndexBlocked(long index);
};
bool CTCUserActionPointBase::IsActionPointIndexBlocked(long index)
{
    if (std::find(BlockedActionPointIndexes.begin(), BlockedActionPointIndexes.end(), index) != BlockedActionPointIndexes.end())
        return true;
    return false;
}