// CPKVoiceHandle::GetEventManager(CAmbientEmitter* emitter) -- the voice table a voice handle talks to: resolve the emitter's voice context (0x00C61CE0) and return the table pointer of its device (context +4, device +0x38)
// Naming (naming wave 21): the "voice table" (context+4 -> device+0x38) is CSoundSystem+0x38, the landed CSoundEventManager (ctor 0x00C11D00, vtable 0x012B2748; Play 0x00C13140): CPKVoiceTable / GetTable -> CSoundEventManager / GetEventManager (one class, one name).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C61CF0, 19 bytes, thiscall `ret 4`: `mov eax,[esp+4] ; push eax ; call
//   0x00C61CE0 ; mov ecx,[eax+4] ; mov eax,[ecx+38h] ; ret 4`.
// Identity (sweep1, 2026-10-25; FINDINGS chunk 442 "0xC61CF0 "CRegion::SetMiniMapRegionExitTextOffsetY" = voice-table lookup
//   (thiscall; CHandleOwner_00c61fb0 declares it __stdcall)"): agent442's landed CPKVoiceHandle::UpdateScaledParameter
//   0x00C61F60 calls it as GetEventManager(emitter) (bound ?GetEventManager@CPKVoiceHandle@@... to 0x00C61CF0) and then the table's slot 25
//   with the handle; the caller at 0x00C61F34 loads `mov ecx,ebp` (the handle) before the call, so it is a thiscall member
//   (`this` unused, ecx passed through to 0x00C61CE0). Its third caller 0x00C61FB0 releases the handle through slot 22.
//   0x00C61CE0 (`ret 4`, `this` unused) follows the emitter's owner chain four words deep. The CRegion name and the landed
//   FABLE_STDCALL stand-in are propagated; descriptive names (libpk: no PDB/RTTI).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c61cf0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
