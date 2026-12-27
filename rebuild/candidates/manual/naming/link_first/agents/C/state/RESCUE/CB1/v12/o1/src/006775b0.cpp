// CReactionMatch_SecondaryAxisCentredMRShifted::CReactionMatch_SecondaryAxisCentredMRShifted -- keeps the axis, the centre and the radius, and the four shifts
// Leaf: ??0CReactionMatch_SecondaryAxisCentredMRShifted@@QAE@W4EOpinionReactionType@@W4EOpinion@@MMMMMM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006775B0, thiscall, `ret 20h`; stores the class table of CReactionMatch_SecondaryAxisCentredMRShifted (RTTI, base CReactionMatch).
// Names: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CREACTIONMATCH_RETAIL_VIRTUALS
#define FABLE_RETAIL_CREACTIONMATCH_SECONDARYAXISCENTREDMRSHIFTED_CLASS
#include "engine/CReactionMatch_SecondaryAxisCentredMRShifted.h"

CReactionMatch_SecondaryAxisCentredMRShifted::CReactionMatch_SecondaryAxisCentredMRShifted(
        EOpinionReactionType type, EOpinion axis, float centre, float radius,
        float mShiftZero, float mShiftWeight, float rShiftZero, float rShiftWeight)
    : CReactionMatch(type), Axis(axis), CentreOnAxis(centre), RadiusOnAxis(radius),
      MShiftZero(mShiftZero), MShiftWeight(mShiftWeight), RShiftZero(rShiftZero), RShiftWeight(rShiftWeight)
{
}
