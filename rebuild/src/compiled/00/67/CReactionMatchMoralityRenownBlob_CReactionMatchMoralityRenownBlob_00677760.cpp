// CReactionMatch_MoralityRenownBlob::CReactionMatch_MoralityRenownBlob(EOpinionReactionType type, float yMin, float yMax, float xMin, float xMax, float scarinessShift, float agreeablenessShift, float attractivenessShift) -- build the blob as an MR pyramid centred midway in both ranges (axes 0 and 1), keeping the three opinion shifts
// Leaf: ??0CReactionMatch_MoralityRenownBlob@@QAE@W4EOpinionReactionType@@MMMMMMM@Z
//
// Retail 0x00677760, 116 bytes (+ int3 padding to 128), thiscall `ret 20h` (type + seven floats), returns `this`.
// Callee: CReactionMatch_AsymmetricPyramid::CReactionMatch_AsymmetricPyramid @ 0x00677620 (landed; `ret 24h`).
// Constant: 0.5f @ 0x0122F59C.
// Identity: vtable 0x0125B748, RTTI .?AVCReactionMatch_MoralityRenownBlob@@ with bases CReactionMatch_MRPyramid,
//   CReactionMatch_AsymmetricPyramid, CReactionMatch (slots 1-4 are MRPyramid's Match 0x00700320 / GetMatchType
//   0x00677740 / TransferBinaryIn 0x006FF810 / TransferBinaryOut 0x006FECA0).  Ego_r.pdb names the ctor
//   ??0CReactionMatch_MoralityRenownBlob@@QAE@W4EOpinionReactionType@@MMMMMMM@Z.  Its one caller is the reaction-match
//   parser at 0x00678E13 (after `push 34h ; call operator new`).
// Layout: engine/CReactionMatch_MRPyramid.h (0x34: the AsymmetricPyramid body +0x00..+0x24, ScarinessShift +0x28,
//   AgreeablenessShift +0x2c, AttractivenessShift +0x30); the blob adds no members (PDB size 0x34).
// Shape: the MRPyramid ctor (out of line at 0x006776D0: `AsymmetricPyramid(type, 0, 1, x.., y..)`, then the three
//   shifts) is inlined here; its own vtable store is dead under the blob's.  Centres are `(max - min) * 0.5f + min`.
#define FABLE_RETAIL_CREACTIONMATCH_RETAIL_VIRTUALS
#define FABLE_RETAIL_CREACTIONMATCH_ASYMMETRICPYRAMID_CLASS
#define FABLE_RETAIL_CREACTIONMATCH_MRPYRAMID_CLASS
#include "engine/CReactionMatch_MoralityRenownBlob.h"

CReactionMatch_MoralityRenownBlob::CReactionMatch_MoralityRenownBlob(EOpinionReactionType type, float yMin, float yMax,
        float xMin, float xMax, float scarinessShift, float agreeablenessShift, float attractivenessShift)
    : CReactionMatch_MRPyramid(type, xMin, (xMax - xMin) * 0.5f + xMin, xMax, yMin, (yMax - yMin) * 0.5f + yMin, yMax,
                               scarinessShift, agreeablenessShift, attractivenessShift)
{
}
