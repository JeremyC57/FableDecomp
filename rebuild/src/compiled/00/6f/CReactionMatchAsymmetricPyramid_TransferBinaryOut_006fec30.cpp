// CReactionMatch_AsymmetricPyramid::TransferBinaryOut(CDataOutputStream& stream) const -- write the reaction type, both opinion axes and the six pyramid floats
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006FEC30, length 112 bytes (vtable 0x0125B718 slot 4).
// Callees: CDataOutputStream::WriteSLONG @ 0x00993EB0 (catalog "WriteCBYTE"; it writes a long) x3,
// CDataOutputStream::WriteFloat @ 0x00993EE0 x6.
// Layout (Ego_r.pdb, engine/CReactionMatch_AsymmetricPyramid.h): CReactionMatch base {vptr, ReactionType +4},
// XAxisOpinionType +8, YAxisOpinionType +0xc (EOpinion), XCentre +0x10, NegInvXRadius +0x14, PosInvXRadius +0x18,
// YCentre +0x1c, NegInvYRadius +0x20, PosInvYRadius +0x24. The generated header models the vptr as a plain
// member and the enums as byte arrays, so this TU uses a polymorphic retail model with the same names and size.
// Shape: stream kept in edi, `this` in esi, nine writes in member order (the CReactionMatch base's ReactionType
// first, written inline).
// Leaf: ?TransferBinaryOut@CReactionMatch_AsymmetricPyramid@@UBEXAAVCDataOutputStream@@@Z
// Naming (P4A_E3A, E3 pilot): the self moves onto the RTTI class: ?TransferBinaryOut@CReactionMatch_AsymmetricPyramid@@UBEXAAVCDataOutputStream@@@Z (slot 4 of 0x0125B718; retail RTTI .?AVCReactionMatch_AsymmetricPyramid@@; Ego_r +
//   FableWin name sets), the virtual of engine/CReactionMatch_AsymmetricPyramid.h under FABLE_RETAIL_CREACTIONMATCH_ASYMMETRICPYRAMID_CLASS (was the row-local polymorphic model
//   CReactionMatch_AsymmetricPyramidRetail, self ?TransferBinaryOut@CReactionMatch_AsymmetricPyramidRetail@@QBEXAAVCDataOutputStream@@@Z). Same layout and member names; the body is unchanged.
#define FABLE_RETAIL_CREACTIONMATCH_ASYMMETRICPYRAMID_CLASS
#include "engine/CReactionMatch_AsymmetricPyramid.h"

class CDataOutputStream { public:
    void WriteFloat(float value);                       // 0x00993EE0
public:
    void WriteSLONG(long);   // 0x00993EB0
};


void CReactionMatch_AsymmetricPyramid::TransferBinaryOut(CDataOutputStream& stream) const
{
    stream.WriteSLONG(ReactionType);
    stream.WriteSLONG(XAxisOpinionType);
    stream.WriteSLONG(YAxisOpinionType);
    stream.WriteFloat(XCentre);
    stream.WriteFloat(NegInvXRadius);
    stream.WriteFloat(PosInvXRadius);
    stream.WriteFloat(YCentre);
    stream.WriteFloat(NegInvYRadius);
    stream.WriteFloat(PosInvYRadius);
}