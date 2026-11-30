// CAnimComponentStrikeSpeedMultiplier::TransferBinaryOut(CDataOutputStream&) const -- write the speed multiplier
// Leaf: ?TransferBinaryOut@CAnimComponentStrikeSpeedMultiplier@@UBEXAAVCDataOutputStream@@@Z
// Header port (NF524, 2026-11-30; NF520 SLOT_QUEUE n37, R520-2 port_onto_header): defined on the real class of
//   engine/CAnimComponentStrikeSpeedMultiplier.h (RTTI vtable 0x01255800 slot 7, the Ego_r.pdb / FableWin.pdb spelling), in the preamble of
//   the landed 0x005DB370. Callee CDataOutputStream::WriteFloat 0x00993EE0 (engine/CDataOutputStream.h). Was
//   ?TransferBinaryOut@CAnimComponentStrikeSpeedMultiplier@@QAEXPAVCDataOutputStream@@@Z (a local pad model, stand-in callee Write_00993ee0).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_ANIMCOMPONENT
#include "fable_string.h"
#include "engine/CDataOutputStream.h"
#include "engine/CAnimComponentStrikeSpeedMultiplier.h"

void CAnimComponentStrikeSpeedMultiplier::TransferBinaryOut(CDataOutputStream& stream) const
{
    stream.WriteFloat(AnimationSpeedMultiplier);
}
