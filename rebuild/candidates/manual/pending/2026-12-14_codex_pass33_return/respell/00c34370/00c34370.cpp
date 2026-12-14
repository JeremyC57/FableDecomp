// Leaf: ?Set@CQuadHolder@@QAEXPBUSPKPlaybackRequest@@PBUSVoiceLevels@@@Z
// Flags: /O2 /Oy /W3
// Descriptive: copy the playback request and voice levels at event +0x38.
#define FABLE_RETAIL_SOUND_EVENT_LEVELS_PASS33
#define FABLE_RETAIL_LIBPK_SOUND_RANGES_PASS33
#define FABLE_RETAIL_SOUND_EVENT_INITIALISE_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_PLAYEVENT
#include "libpk/CSoundEventGroup.h"
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#include "libpk/CSoundEventManager.h"

void CQuadHolder::Set(const SPKPlaybackRequest* request, const SVoiceLevels* levels)
{
    if ((m_mode = request->Is3D) != 0) {
        Value = request->Position;
        Distance.SetX(request->MinDistance);
        Distance.SetY(request->MaxDistance);
        Fade.SetX(0.0f);
        Fade.SetY(request->FadeEnd);
        Reserved24 = request->m_callback;
    } else {
        m_pan = request->Pan;
    }
    Levels = *levels;
}
