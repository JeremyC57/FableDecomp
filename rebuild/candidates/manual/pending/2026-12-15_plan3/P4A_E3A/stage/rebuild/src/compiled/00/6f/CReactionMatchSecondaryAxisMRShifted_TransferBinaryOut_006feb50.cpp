// CReactionMatch_SecondaryAxisMRShifted::TransferBinaryOut(CDataOutputStream& stream) const -- write the reaction type, the secondary axis and the six axis/shift floats
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006FEB50, length 101 bytes (virtual, slot 4).
// Callees: CDataOutputStream::WriteSLONG @ 0x00993EB0 (catalog "WriteCBYTE"; it writes a long) x2,
// CDataOutputStream::WriteFloat @ 0x00993EE0 x6.
// Layout (Ego_r.pdb, engine/CReactionMatch_SecondaryAxisMRShifted.h): CReactionMatch base {vptr, ReactionType +4}, Axis +8 (EOpinion),
// LowerBoundOnAxis +0xc, InvIntervalOnAxis +0x10, MShiftZero +0x14, MShiftWeight +0x18, RShiftZero +0x1c, RShiftWeight +0x20.
// The generated header models the vptr as a plain member, so this TU uses a polymorphic retail model with the
// same names and size. Shape: stream in edi, `this` in esi, eight writes in member order.
// Leaf: ?TransferBinaryOut@CReactionMatch_SecondaryAxisMRShifted@@UBEXAAVCDataOutputStream@@@Z
// Naming (P4A_E3A, E3 pilot): the self moves onto the RTTI class: ?TransferBinaryOut@CReactionMatch_SecondaryAxisMRShifted@@UBEXAAVCDataOutputStream@@@Z (slot 4 of 0x0125B6E8; retail RTTI .?AVCReactionMatch_SecondaryAxisMRShifted@@; Ego_r +
//   FableWin name sets), the virtual of engine/CReactionMatch_SecondaryAxisMRShifted.h under FABLE_RETAIL_CREACTIONMATCH_SECONDARYAXISMRSHIFTED_CLASS (was the row-local polymorphic model
//   CReactionMatch_SecondaryAxisMRShiftedRetail, self ?TransferBinaryOut@CReactionMatch_SecondaryAxisMRShiftedRetail@@QBEXAAVCDataOutputStream@@@Z). Same layout and member names; the body is unchanged.
#define FABLE_RETAIL_CREACTIONMATCH_SECONDARYAXISMRSHIFTED_CLASS
#include "engine/CReactionMatch_SecondaryAxisMRShifted.h"

class CDataOutputStream { public:
    void WriteFloat(float value);                       // 0x00993EE0
public:
    void WriteSLONG(long);   // 0x00993EB0
};


void CReactionMatch_SecondaryAxisMRShifted::TransferBinaryOut(CDataOutputStream& stream) const
{
    stream.WriteSLONG(ReactionType);
    stream.WriteSLONG(Axis);
    stream.WriteFloat(LowerBoundOnAxis);
    stream.WriteFloat(InvIntervalOnAxis);
    stream.WriteFloat(MShiftZero);
    stream.WriteFloat(MShiftWeight);
    stream.WriteFloat(RShiftZero);
    stream.WriteFloat(RShiftWeight);
}