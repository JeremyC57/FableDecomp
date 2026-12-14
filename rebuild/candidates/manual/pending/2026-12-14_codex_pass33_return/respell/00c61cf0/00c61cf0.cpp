// Leaf: ?GetEventManager@CPKVoiceHandle@@QAEPAUCSoundEventManager@@PAVCAmbientEmitter@@@Z
// Flags: /O2 /Oy /W3
// Descriptive: event manager chain via emitter zone, scene and grid world.
#define FABLE_RETAIL_AMBIENT_EVENT_MANAGER_PASS33
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50
#define FABLE_RETAIL_AMBIENT_EVENT_PASS32
#define FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CAmbientEvent.h"

FABLE_STATIC_ASSERT(offsetof(CGridListenerHolder,EventManager)==0x38);
FABLE_STATIC_ASSERT(offsetof(CGridListenerLink,Holder)==4);

CSoundEventManager* CPKVoiceHandle::GetEventManager(CAmbientEmitter* emitter)
{
    return GetContext(emitter)->Holder->EventManager;
}
