// CReactionMatch_SecondaryAxisMRShifted::CReactionMatch_SecondaryAxisMRShifted -- keeps the axis, the lower bound and one over the interval, and the four shifts
// Leaf: ??0CReactionMatch_SecondaryAxisMRShifted@@QAE@W4EOpinionReactionType@@W4EOpinion@@MMMMMM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00677540, thiscall, `ret 20h`; stores the class table 0x0125B6E8 (RTTI: CReactionMatch_SecondaryAxisMRShifted : CReactionMatch).
// Names: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CREACTIONMATCH_RETAIL_VIRTUALS
#define FABLE_RETAIL_CREACTIONMATCH_SECONDARYAXISMRSHIFTED_CLASS
#include "engine/CReactionMatch_SecondaryAxisMRShifted.h"

CReactionMatch_SecondaryAxisMRShifted::CReactionMatch_SecondaryAxisMRShifted(
        EOpinionReactionType type, EOpinion axis, float lowerBound, float upperBound,
        float mShiftZero, float mShiftWeight, float rShiftZero, float rShiftWeight)
    : CReactionMatch(type), Axis(axis), LowerBoundOnAxis(lowerBound), InvIntervalOnAxis(1.0f / (upperBound - lowerBound)),
      MShiftZero(mShiftZero), MShiftWeight(mShiftWeight), RShiftZero(rShiftZero), RShiftWeight(rShiftWeight)
{
}
