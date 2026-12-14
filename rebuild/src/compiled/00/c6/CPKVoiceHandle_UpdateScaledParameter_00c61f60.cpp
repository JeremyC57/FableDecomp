// CPKVoiceHandle::UpdateScaledParameter(CAmbientEmitter* emitter) -- push the emitter's ramped value (times the owner's scale unless unscaled) to the live voice
// Naming (naming wave 21): the "voice table" (context+4 -> device+0x38) is CSoundSystem+0x38, the landed CSoundEventManager (ctor 0x00C11D00, vtable 0x012B2748; Play 0x00C13140): CPKVoiceTable / GetTable -> CSoundEventManager / GetEventManager (one class, one name).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C61F60, 80 bytes (thiscall, `ret 4`).
// Callees: the emitter getter 0x00C44A90 (a ramped value 0x00C38510 times the owner's +0x160 float), the owner's +0x4c
//   ramped parameter 0x00C45940, the voice-table lookup 0x00C61CF0 (a thiscall member: `mov ecx,esi` before it), then
//   the table's vtable slot 25 (+0x64) with (handle, value).
// Identity: the manifest's "CRegion_UpdateMouseCursorPosition" is a propagated label. `this` is the same voice-handle
//   object as 0x00C61FB0 (handle at +0xc, -1 = none; that row releases it through slot 22). Descriptive names: the
//   parameter is most likely a gain/volume but nothing in the image names it.
// Shape: the float lives in the dead `emitter` argument slot; any of `v *= s`, `v = v * s`, `v = s * v` matches.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c61f60 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
