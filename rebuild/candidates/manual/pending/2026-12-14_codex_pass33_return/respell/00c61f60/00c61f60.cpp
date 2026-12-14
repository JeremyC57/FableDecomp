// Leaf: ?UpdateScaledParameter@CPKVoiceHandle@@QAEXPAVCAmbientEmitter@@@Z
// Flags: /O2 /Oy /W3
// Descriptive: ambient event handle using the LHA gain operation at slot 25.
#define FABLE_RETAIL_AMBIENT_HANDLE_GAIN_PASS33
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_EVENT_POSITION_PASS23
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

FABLE_STATIC_ASSERT(offsetof(CPKVoiceHandle,Random)==8);
FABLE_STATIC_ASSERT(offsetof(CPKVoiceHandle,Handle)==12);
FABLE_STATIC_ASSERT(sizeof(CPKVoiceHandle)==16);

void CPKVoiceHandle::UpdateScaledParameter(CAmbientEmitter* emitter)
{
    if (Handle>=0) {
        float gain=emitter->GetVolume();
        if (!Random)
            gain*=emitter->Zone->Cube.GetLevel();
        GetEventManager(emitter)->EventSetGain(Handle,gain);
    }
}
