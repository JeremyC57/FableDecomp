// CAmbientTrigger::Schedule(CAmbientSource* source) -- picks the trigger's next due time from the bank's delay source at the sound's play probability, then adds the trigger to the source's list of waiting triggers
// Leaf: ?Schedule@CAmbientTrigger@@QAEXPAVCAmbientSource@@@Z
// Naming (NE3, 2026-12-22): was CInitialiser::ResolveMovementBandType(SParticle*), a propagated manifest label. The landed callers CAmbientSource::ProcessTriggers
//   0x00C46F90 and CreateTriggers 0x00C47050 spell it so. The twin of CAmbientEvent::Reschedule 0x00C61CA0. Descriptive (libpk: no PDB, no RTTI).
// Retail: Fable.exe 0x00C62400, 57 bytes.
// Callees: CSoundPlayParameters::GetProbability 0x00C1BB00 on the sound's play parameters at +8; GetContext 0x00C623F0; CEmitterDelay::PickDelay 0x00C2D100 on the
//   member at +0x70 of the bank; slot 9 (+0x24) of the source's list at +8.
// Shape: the float argument is pushed before the GetContext call (right-to-left evaluation), the result stored to +4.
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#define FABLE_RETAIL_AMBIENT_TRIGGER_SCHEDULE
#include "libpk/CAmbientTrigger.h"
#include "libpk/CCustomDriver.h"
#include "libpk/CAmbientSource.h"

void CAmbientTrigger::Schedule(CAmbientSource* source)
{
    m_time = reinterpret_cast<CBankDelayView*>(GetContext(source))->m_delay.PickDelay(reinterpret_cast<CDriver*>(m_soundId)->Params.GetProbability());
    source->m_triggers.Add(this);
}
