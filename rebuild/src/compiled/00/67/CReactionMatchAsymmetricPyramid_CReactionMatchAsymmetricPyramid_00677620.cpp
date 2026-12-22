// CReactionMatch_AsymmetricPyramid::CReactionMatch_AsymmetricPyramid(type, xAxis, yAxis, xMin, xCentre, xMax, yMin, yCentre, yMax) -- store the axes and centres, precompute the four inverse half-widths
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00677620, length 114 bytes (`ret 24h`, nine arguments).
// Vtable 0x0125B718 (rtti-vtables.tsv: CReactionMatch_AsymmetricPyramid, slot 1 Match 0x007002A0, slot 4
// TransferBinaryOut 0x006FEC30). No callees.
// Layout (Ego_r.pdb, engine/CReactionMatch_AsymmetricPyramid.h): CReactionMatch base {vptr, ReactionType +4},
// XAxisOpinionType +8, YAxisOpinionType +0xc, XCentre +0x10, NegInvXRadius +0x14, PosInvXRadius +0x18,
// YCentre +0x1c, NegInvYRadius +0x20, PosInvYRadius +0x24 (polymorphic retail model, same names and size).
// Shape: the inline CReactionMatch constructor stores ReactionType, and its own vtable store is dead under the derived one; the radii are `1.0f / (centre - min)` and `1.0f / (max - centre)`
// (`fsub ; fdivr [1.0f]`).
// Leaf: ??0CReactionMatch_AsymmetricPyramid@@QAE@W4EOpinionReactionType@@W4EOpinion@@1MMMMMM@Z
// Naming (GEN5, 2026-12-22, kit GEN_GDEL_1): the self was ??0CReactionMatch_AsymmetricPyramidRetail@@QAE@JJJMMMMMM@Z.
#define FABLE_RETAIL_CREACTIONMATCH_RETAIL_VIRTUALS
#define FABLE_RETAIL_CREACTIONMATCH_ASYMMETRICPYRAMID_CLASS
#include "engine/CReactionMatch_AsymmetricPyramid.h"

CReactionMatch_AsymmetricPyramid::CReactionMatch_AsymmetricPyramid(EOpinionReactionType type, EOpinion xAxis, EOpinion yAxis,
        float xMin, float xCentre, float xMax, float yMin, float yCentre, float yMax)
    : CReactionMatch(type),
      XAxisOpinionType(xAxis), YAxisOpinionType(yAxis),
      XCentre(xCentre), NegInvXRadius(1.0f / (xCentre - xMin)), PosInvXRadius(1.0f / (xMax - xCentre)),
      YCentre(yCentre), NegInvYRadius(1.0f / (yCentre - yMin)), PosInvYRadius(1.0f / (yMax - yCentre))
{
}
