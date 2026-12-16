// CReactionMatch_MRPyramid::TransferBinaryOut(CDataOutputStream& stream) const -- write the asymmetric-pyramid base state, then the three MR shift floats
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006FECA0, length 52 bytes (virtual).
// Callees: CReactionMatch_AsymmetricPyramid::TransferBinaryOut @ 0x006FEC30 (the base-class override, called
// non-virtually), CDataOutputStream::WriteFloat @ 0x00993EE0 (x3).
// Layout: engine/CReactionMatch_MRPyramid.h (PDB names): ScarinessShift +0x28, AgreeablenessShift +0x2c,
// AttractivenessShift +0x30; the words +0x04..+0x24 are the flattened CReactionMatch_AsymmetricPyramid base
// (engine/CReactionMatch_AsymmetricPyramid.h).
// Shape: the explicit `Base::TransferBinaryOut(stream)` first (stream loaded into edi before `this` moves to esi),
// then the three floats in declaration order. The base call is reached through a shell over the base layout
// because the generated headers are plain layout structs with no inheritance.
// Leaf: ?TransferBinaryOut@CReactionMatch_MRPyramid@@UBEXAAVCDataOutputStream@@@Z
// Naming (P4A_E3A, E3 pilot): the self moves onto the RTTI class: ?TransferBinaryOut@CReactionMatch_MRPyramid@@UBEXAAVCDataOutputStream@@@Z (slot 4 of 0x0125B730;
//   retail RTTI .?AVCReactionMatch_MRPyramid@@; Ego_r + FableWin name sets), the virtual of engine/CReactionMatch_MRPyramid.h under
//   FABLE_RETAIL_CREACTIONMATCH_MRPYRAMID_CLASS (was the row-local subclass CReactionMatch_MRPyramid_TransferBinaryOut, self ?TransferBinaryOut@CReactionMatch_MRPyramid_TransferBinaryOut@@QBEXAAVCDataOutputStream@@@Z).
//   The base call is now the header class's CReactionMatch_AsymmetricPyramid::TransferBinaryOut (?TransferBinaryOut@CReactionMatch_AsymmetricPyramid@@UBEXAAVCDataOutputStream@@@Z, 0x006FEC30,
//   the landed row's self after this kit; was the row-local CReactionMatch_AsymmetricPyramid_TransferBinaryOut spelling). The row keeps its local
//   CDataOutputStream model (the T3 nf318 / nf321 attempts moved onto the shared stream header and graded DIFFER).
#define FABLE_RETAIL_CREACTIONMATCH_ASYMMETRICPYRAMID_CLASS
#define FABLE_RETAIL_CREACTIONMATCH_MRPYRAMID_CLASS
#include "engine/CReactionMatch_AsymmetricPyramid.h"
#include "engine/CReactionMatch_MRPyramid.h"

class CDataOutputStream { public:
    void WriteFloat(float value);                       // 0x00993EE0
};

void CReactionMatch_MRPyramid::TransferBinaryOut(CDataOutputStream& stream) const
{
    CReactionMatch_AsymmetricPyramid::TransferBinaryOut(stream);
    stream.WriteFloat(ScarinessShift);
    stream.WriteFloat(AgreeablenessShift);
    stream.WriteFloat(AttractivenessShift);
}