// CCodaPlayback::UpdateReverbLevel(CSoundEventManager* manager) -- jumps to the function that reads the manager's reverb fader
// Leaf: ?UpdateReverbLevel@CCodaPlayback@@QAEXPAUCSoundEventManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C27540, 5 bytes: jmp 0x00C271E0. One caller, CSoundEventManager::UpdatePlaybackReverbLevels 0x00C12000, for
//   each element of the CCodaPlayback pool, with the manager as the argument.
// Same class: CPhysicalPlayer, the landed class name of 0x00C271E0 and 0x00C271F0, and CCodaPlayback are one class (class table 0x012B4034); a later
//   kit merges the two names. The cast below is only between the two names.
// Descriptive name (libpk has no PDB or RTTI; three PDBs searched, type records included); basis in rebuild/oracles/descriptive_names.tsv.
#define FABLE_RETAIL_CCODAPLAYBACK_UPDATEREVERBLEVEL
#include "libpk/CCodaPlayback.h"
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
#define FABLE_RETAIL_CPHYSICALPLAYER_UPDATEMANAGERTIME
#include "libpk/CSoundEventGroup.h"

void CCodaPlayback::UpdateReverbLevel(CSoundEventManager* manager)
{
    reinterpret_cast<CPhysicalPlayer*>(this)->UpdateManagerTime(manager);
}
