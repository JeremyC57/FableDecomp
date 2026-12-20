// NCreatureMode::CModeBriarRoseConcentrate::IsRemoveOnDeactivate() const -- true: the mode is removed when it deactivates
// Leaf: ?IsRemoveOnDeactivate@CModeBriarRoseConcentrate@NCreatureMode@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00741FD0, thiscall: `mov al,1 ; ret`.
// Name evidence: FableWin.pdb 0x024C1080 (one PDB) ?IsRemoveOnDeactivate@CModeBriarRoseConcentrate@NCreatureMode@@UBE_NXZ; retail symbol map tier P1 (vt,cdxr: the retail RTTI vftable of NCreatureMode::CModeBriarRoseConcentrate, the slot = the donor
//   vftable slot). Was a shared made-up stand-in (group-1 collision).
// Class: engine/NCreatureMode_CModeBriarRoseConcentrate.h (declares IsRemoveOnDeactivate).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#include "engine/ETCInterfaceType.h"
#include "fable_string.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
#include "engine/NCreatureMode_CModeBriarRoseConcentrate.h"

bool NCreatureMode::CModeBriarRoseConcentrate::IsRemoveOnDeactivate() const
{
    return true;
}
