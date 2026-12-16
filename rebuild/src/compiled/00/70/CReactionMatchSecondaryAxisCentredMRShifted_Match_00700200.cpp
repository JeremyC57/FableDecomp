// CReactionMatch_SecondaryAxisCentredMRShifted::Match(const COpinionSet& opinions) -- closeness to the axis centre (floored at 0) plus the M/R opinion shifts, clamped to [0, 1]
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00700200, length 153 bytes (virtual). No callees.
// Layout (Ego_r.pdb, engine/CReactionMatch_SecondaryAxisCentredMRShifted.h): Axis +8 (EOpinion), CentreOnAxis +0xc,
// RadiusOnAxis +0x10, MShiftZero +0x14, MShiftWeight +0x18, RShiftZero +0x1c, RShiftWeight +0x20 (polymorphic
// retail model, same names and size). COpinionSet (PDB) is one CArray<float> whose first word is the element
// pointer; opinion 0 drives the M shift and opinion 1 the R shift.
// Shape: the closeness `1 - |v - centre| / radius` stays on the FPU (`fcom` then `fstp st(0) ; fld 0` for the
// floor); the sum is a named float local (dead argument slot, `fstp ; fld`) clamped through an inline reference
// Clamp(v, lo, hi) whose 0.0f/1.0f temporaries live in the frame.
// Leaf: ?Match@CReactionMatch_SecondaryAxisCentredMRShifted@@UAEMABVCOpinionSet@@@Z
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
#include <math.h>
// Naming (P4A_E3A, E3 pilot): the self moves onto the RTTI class: ?Match@CReactionMatch_SecondaryAxisCentredMRShifted@@UAEMABVCOpinionSet@@@Z (slot 1 of 0x0125B700; retail RTTI .?AVCReactionMatch_SecondaryAxisCentredMRShifted@@; Ego_r +
//   FableWin name sets), the virtual of engine/CReactionMatch_SecondaryAxisCentredMRShifted.h under FABLE_RETAIL_CREACTIONMATCH_SECONDARYAXISCENTREDMRSHIFTED_CLASS (was the row-local polymorphic model
//   CReactionMatch_SecondaryAxisCentredMRShiftedRetail, self ?Match@CReactionMatch_SecondaryAxisCentredMRShiftedRetail@@QAEMABVCOpinionSet@@@Z). Same layout and member names; the body is unchanged.
#define FABLE_RETAIL_CREACTIONMATCH_SECONDARYAXISCENTREDMRSHIFTED_CLASS
#include "engine/CReactionMatch_SecondaryAxisCentredMRShifted.h"

#include "engine/CArray.h"

class COpinionSet { public:
    CArray<float> OpinionValues;                        // +0x00
};


inline const float& Clamp(const float& v, const float& lo, const float& hi)
{
    if (v < lo)
        return lo;
    if (v > hi)
        return hi;
    return v;
}

float CReactionMatch_SecondaryAxisCentredMRShifted::Match(const COpinionSet& opinions)
{
    float closeness = 1.0f - (float)fabs(opinions.OpinionValues[Axis] - CentreOnAxis) / RadiusOnAxis;
    if (closeness < 0.0f)
        closeness = 0.0f;
    float r = closeness + (opinions.OpinionValues[0] - MShiftZero) * MShiftWeight
                        + (opinions.OpinionValues[1] - RShiftZero) * RShiftWeight;
    return Clamp(r, 0.0f, 1.0f);
}