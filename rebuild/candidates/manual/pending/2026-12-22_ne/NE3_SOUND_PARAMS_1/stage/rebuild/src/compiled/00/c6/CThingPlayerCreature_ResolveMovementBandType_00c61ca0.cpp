// CAmbientEvent::Reschedule(CAmbientEmitter* emitter) -- picks the event's next due time from the bank's delay source at the sound's play probability, then adds the event to the emitter's list of due events
// Leaf: ?Reschedule@CAmbientEvent@@QAEXPAVCAmbientEmitter@@@Z
// Naming (NE3, 2026-12-22): was CInitialiser::ResolveMovementBandType(SParticle*), a propagated manifest label. The landed callers CAmbientEmitter::ProcessEvents
//   0x00C44BD0 and InitializeThingFilters 0x00C44C50 spell it so; the event record is the one of the landed constructor 0x00C61C70. Descriptive (libpk: no PDB, no RTTI).
// Retail: Fable.exe 0x00C61CA0, 55 bytes.
// Callees: CSoundPlayParameters::GetProbability 0x00C1BB00 on the sound's play parameters at +8; CEmitterDelay::PickDelay 0x00C2D100 on the member at +0x70 of the
//   sound bank, reached through the emitter's chain as in CPKVoiceHandle::GetContext 0x00C61CE0 (inlined here); slot 9 (+0x24) of the emitter's list at +0x20.
// Shape: the probability is computed first (x87 result stored into the pushed argument slot), the chain walked after it (right-to-left argument evaluation),
//   the result stored to +4 after the call.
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
#define FABLE_RETAIL_AMBIENT_EVENT_RESCHEDULE
#include "libpk/CAmbientSchedule.h"
#include "libpk/CAmbientEvent.h"
#include "libpk/CCustomDriver.h"

void CAmbientEvent::Reschedule(CAmbientEmitter* emitter)
{
    DueTime = reinterpret_cast<CBankDelayView*>(emitter->Zone->Scene->Grid.World->Link)->m_delay.PickDelay(static_cast<CDriver*>(SoundDefinition)->Params.GetProbability());
    emitter->Events.Add(this);
}
