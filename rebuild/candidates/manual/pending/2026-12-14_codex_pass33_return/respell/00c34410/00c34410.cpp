// Leaf: ?GetPitch@CQuadHolder@@QBEMPBUCSoundEventManager@@@Z
// Flags: /O2 /Oy /W3
// Descriptive: libpk event playback. See PROOF.md.
#define FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
#define FABLE_RETAIL_SOUND_SYSTEM_OWNER_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_LIBPK_SOUND_RANGES_PASS33
#include "libpk/CSoundSystem.h"
#include "libpk/CSoundPosition.h"
FABLE_STATIC_ASSERT(offsetof(CSoundSystem,Params)==0x34);
FABLE_STATIC_ASSERT(offsetof(CSoundEventManager,Owner)==4);
FABLE_STATIC_ASSERT(offsetof(CQuadHolder,Reserved3e)==0x3e);

float CQuadHolder::GetPitch(const CSoundEventManager* manager) const
{
    float pitch = m_userPitch * m_basePitch;
    return manager->Owner->Params->GetPitch(pitch, Reserved3e);
}
