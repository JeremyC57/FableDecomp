// CAIStateGroupBase::GetPlayerManager() const -- the player manager of the state group's brain (PBrain->PlayerManager)
// Leaf: ?GetPlayerManager@CAIStateGroupBase@@IBEAAVCPlayerManager@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008FCF90, 7 bytes: mov eax,[ecx+4] ; mov eax,[eax+0x20] ; ret.
// Name (PLAN6 kit P2_AISGB_1; was the stand-in C008fcf90::M() over an opaque view): Ego_r.pdb / FableWin.pdb
//   ?GetPlayerManager@CAIStateGroupBase@@IBEAAVCPlayerManager@@XZ (protected const, CPlayerManager& result), declared in
//   engine/CAIStateGroupBase.h (AIACTIONS + SPEECH opt-in); 0x00933310 and 0x009162F0 already bind it. Layout: Ego_r.pdb
//   CAIStateGroupBase PBrain +0x04, CAIBrain PlayerManager +0x20.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"

CPlayerManager& CAIStateGroupBase::GetPlayerManager() const
{
    return *PBrain->PlayerManager;
}
