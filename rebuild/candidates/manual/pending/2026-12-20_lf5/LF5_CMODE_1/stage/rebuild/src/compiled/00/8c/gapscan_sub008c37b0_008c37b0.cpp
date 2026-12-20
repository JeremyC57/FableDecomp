// NCreatureMode::CModeBriarRoseTeleportIntangible::IsRemoveOnDeactivate() const -- true: the mode is removed when it deactivates
// Leaf: ?IsRemoveOnDeactivate@CModeBriarRoseTeleportIntangible@NCreatureMode@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008C37B0, thiscall: `mov al,1 ; ret`.
// Name evidence: FableWin.pdb 0x02A141D0 (one PDB) ?IsRemoveOnDeactivate@CModeBriarRoseTeleportIntangible@NCreatureMode@@UBE_NXZ; retail symbol map tier P1 (vt,cdxr: the retail RTTI vftable of NCreatureMode::CModeBriarRoseTeleportIntangible, the slot = the donor
//   vftable slot). Was a shared made-up stand-in (group-1 collision).
// Class: no shared header models NCreatureMode::CModeBriarRoseTeleportIntangible; a local declaration over the shared CModeStandBase, as the landed
//   0x00743CB0 CModeIceTrollGroundSmashIcicleAssault::IsRemoveOnDeactivate.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#include "engine/ETCInterfaceType.h"
#include "fable_string.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"

namespace NCreatureMode {
class CModeBriarRoseTeleportIntangible : public CModeStandBase {
public:
    virtual bool IsRemoveOnDeactivate() const;
};
}

bool NCreatureMode::CModeBriarRoseTeleportIntangible::IsRemoveOnDeactivate() const
{
    return true;
}
