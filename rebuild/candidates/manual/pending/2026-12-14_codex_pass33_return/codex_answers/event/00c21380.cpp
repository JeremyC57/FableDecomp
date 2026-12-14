// Leaf: ?GetGain@CSoundEvent@@UAEMPAUCSoundEventManager@@PAJ@Z
// Flags: /O2 /Oy /W3
// Descriptive: libpk event member compiled independently. See ISOLATION.tsv.
#define FABLE_RETAIL_EVENT_PLAYBACK_PASS33
#define FABLE_RETAIL_LIBPK_SOUND_RANGES_PASS33
#include "rebuild_abi.h"
#define FABLE_RETAIL_LIBPK_TRACKED_POSITION_PASS33
#define FABLE_RETAIL_SOUND_EVENT_INITIALISE_PASS33
#define FABLE_RETAIL_EVENT_RESUME_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#include "libpk/CSoundEventGroup.h"
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_EVENT_PARAMS_CALLBACK_PASS32
#include "libpk/CSoundEventManager.h"
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#include "fable_assert.h"

float CSoundEvent::GetGain(CSoundEventManager* manager,long* remaining)
{
    SSamplePlaybackPosition position;
    GetPlaybackPosition(manager, &position);
    *remaining = position.LoopsRemaining;
    return position.Fraction;
}
