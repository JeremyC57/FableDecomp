// CReactionMatch_MRPyramid::Match(const COpinionSet& opinions) -- the asymmetric-pyramid match plus the three MR opinion shifts, clamped to [0, 1]
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00700320, length 122 bytes (virtual).
// Callees: CReactionMatch_AsymmetricPyramid::Match @ 0x007002A0 (the base override, called non-virtually; its real
// body is reconstructed above under `auto_inline(off)` because retail keeps `this` in ecx across the call, which
// VC7.1 only does when it has compiled the callee earlier in the same TU).
// Layout (Ego_r.pdb, engine/CReactionMatch_MRPyramid.h): the AsymmetricPyramid base +0x00..+0x24, ScarinessShift
// +0x28, AgreeablenessShift +0x2c, AttractivenessShift +0x30; opinion values 2, 3, 4 are scaled by them.
// Shape: the result is a named float local (in the dead argument slot) clamped through an inline reference
// Clamp(v, lo, hi) whose 0.0f/1.0f temporaries live in the frame (`lea eax,[esp] ; fld [eax]`).
// Leaf: ?Match@CReactionMatch_MRPyramid@@UAEMABVCOpinionSet@@@Z
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Naming (P4A_E3A, E3 pilot): the self moves onto the RTTI class: ?Match@CReactionMatch_MRPyramid@@UAEMABVCOpinionSet@@@Z (slot 1 of
//   0x0125B730; retail RTTI .?AVCReactionMatch_MRPyramid@@; Ego_r + FableWin name sets), the virtual of engine/CReactionMatch_MRPyramid.h
//   under FABLE_RETAIL_CREACTIONMATCH_MRPYRAMID_CLASS (was the row-local model CReactionMatch_MRPyramidRetail, self
//   ?Match@CReactionMatch_MRPyramidRetail@@QAEMABVCOpinionSet@@@Z).
// TU (P4A_E3A): retail 0x007002A0 CReactionMatch_AsymmetricPyramid::Match (123 bytes) ends right before this function and is compiled in
//   the same translation unit: this body keeps `this` in ecx across the call to it (no save), which VC7.1 does only for a callee whose
//   body it has in the TU. Its body below (under auto_inline(off), as before) is now the header class's virtual
//   ?Match@CReactionMatch_AsymmetricPyramid@@UAEMABVCOpinionSet@@@Z, and 0x007002A0 is an Option S thin row that includes this file (was
//   the row-local model CReactionMatch_AsymmetricPyramidRetail, one body in each of the two objects).
#define FABLE_RETAIL_CREACTIONMATCH_ASYMMETRICPYRAMID_CLASS
#define FABLE_RETAIL_CREACTIONMATCH_MRPYRAMID_CLASS
#include "engine/CReactionMatch_AsymmetricPyramid.h"
#include "engine/CReactionMatch_MRPyramid.h"

#include "engine/CArray.h"

class COpinionSet { public:
    CArray<float> OpinionValues;                        // +0x00
};

#pragma auto_inline(off)
float CReactionMatch_AsymmetricPyramid::Match(const COpinionSet& opinions)
{
    const float& x = opinions.OpinionValues[XAxisOpinionType];
    float dx;
    if (x < XCentre)
        dx = (XCentre - x) * NegInvXRadius;
    else
        dx = (x - XCentre) * PosInvXRadius;
    const float& y = opinions.OpinionValues[YAxisOpinionType];
    float dy;
    if (y < YCentre)
        dy = (YCentre - y) * NegInvYRadius;
    else
        dy = (y - YCentre) * PosInvYRadius;
    if (dx > dy)
        return 1.0f - dx;
    return 1.0f - dy;
}
#pragma auto_inline(on)

inline const float& Clamp(const float& v, const float& lo, const float& hi)
{
    if (v < lo)
        return lo;
    if (v > hi)
        return hi;
    return v;
}

float CReactionMatch_MRPyramid::Match(const COpinionSet& opinions)
{
    float r = CReactionMatch_AsymmetricPyramid::Match(opinions);
    r += opinions.OpinionValues[2] * ScarinessShift;
    r += opinions.OpinionValues[3] * AgreeablenessShift;
    r += opinions.OpinionValues[4] * AttractivenessShift;
    return Clamp(r, 0.0f, 1.0f);
}