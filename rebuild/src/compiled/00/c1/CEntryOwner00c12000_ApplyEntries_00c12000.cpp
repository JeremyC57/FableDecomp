// CSoundEventManager::UpdatePlaybackReverbLevels() -- calls UpdateReverbLevel for every playback of the pool that has an event
// Leaf: ?UpdatePlaybackReverbLevels@CSoundEventManager@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C12000, 61 bytes. One caller, CSoundEventManager::UpdateReverb 0x00C12040.
// Evidence: +0x224 is the CCodaPlayback pool of the manager's event set (count +0x228, accessor 0x00C13700, element +4 the event), the one
//   CSoundEventManager::UpdatePlaybacks 0x00C11F50 goes over; the call for each playback, 0x00C27540, reads the reverb fader's output.
// Descriptive name (libpk has no PDB or RTTI; three PDBs searched, type records included); basis in rebuild/oracles/descriptive_names.tsv.
// Shape: the pool's address is formed once outside the loop and its count is read again in each pass.
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_LISTENER_SPACE_SOURCE_PASS23
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_REVERB
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#define FABLE_RETAIL_CCODAPLAYBACK_UPDATEREVERBLEVEL
#include "libpk/CSoundEventManager.h"
#include "libpk/CCodaPlayback.h"

void CSoundEventManager::UpdatePlaybackReverbLevels()
{
    for (unsigned long i = 0; i < m_events.Playbacks.m_count; ++i) {
        CCodaPlayback* playback = m_events.Playbacks.Get(i);
        if (playback->PEvent)
            playback->UpdateReverbLevel(this);
    }
}
