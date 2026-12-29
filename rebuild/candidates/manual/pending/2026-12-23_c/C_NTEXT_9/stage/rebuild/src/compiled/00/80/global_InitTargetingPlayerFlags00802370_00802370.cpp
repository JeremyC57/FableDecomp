// CTCTargetingPlayer::StatRegisterClass() -- sets the two test switches of the class to their start values (first on, second off)
// Leaf: ?StatRegisterClass@CTCTargetingPlayer@@SIXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00802370, 15 bytes, no arguments. Name: Ego_r.pdb and FableWin.pdb.
// Caller: Init_RegisterGameComponents 0x004EE23F (call at 0x004EE28B) in its run of per-class init calls.
// Data: the private statics PlayerTargetingLineOfSightTest 0x013BAF20 (read at 0x0080517F) and PlayerTargetingBuildingVolumeTest 0x013BAF21 (read at
//   0x00804234); names from Ego_d.pdb (one PDB).
#define FABLE_RETAIL_CTCTARGETINGPLAYER_STATREGISTERCLASS_DECL
#define FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCTARGETINGPLAYER
#include "engine/EPlayerMode.h"
#include "engine/CThing.h"
#include "engine/CTCTargetingPlayer.h"
#include "engine/CTargetingDef.h"

void FABLE_FASTCALL CTCTargetingPlayer::StatRegisterClass()
{
    PlayerTargetingLineOfSightTest = true;
    PlayerTargetingBuildingVolumeTest = false;
}
