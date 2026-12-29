// CSoundEventManager::StartEvent(CSample* sample, const CSoundPlayParameters* source, long flags, CDriver* driver, const CPKVoiceParams* voice, long* eventId) -- under the library lock: take the driver's play parameters (or the defaults), apply the voice's overrides, roll the play chance (frequency scale against rand()/32767; none when it is not positive), let the manager resolve an existing instance of the sample (0x00C11230), default the priority to 1, acquire a free event (stealing a lower-priority one), and initialise it with the levels (volume, pitch + pan-scaled random spread, fade-in, group, the voice's volume and pitch), the playback request built from the voice and the (flags, delay) key under the caller's id or the next one; returns the event when it went active, else null
// Leaf: ?StartEvent@CSoundEventManager@@QAEPAUCSoundEvent@@PAUCSample@@PBUCSoundPlayParameters@@JPAUCDriver@@PBUCPKVoiceParams@@PAJ@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C12940, 912 bytes, thiscall `ret 18h`, EH frame (state 0 = the scoped lock), `edi` pushed late.
// Identity: libpk audio (no PDB / RTTI): descriptive names. The only caller is the landed 0x00C12CD0 (it forwards (driver +4,
//   &driver +8, flags, driver, voice, id) under the same lock; landed as CTCHeroExperience_00c12cd0::Lookup, a propagated label),
//   in the CSoundEventManager method range 0x00C10C90..0x00C13470 (vtable 0x012B2748). The manifest label
//   "CTCHero_HandleCombatActions" is propagated and wrong. `voice` is the landed 0x50-byte CPKVoiceParams (its first 0x1C bytes
//   are the CSoundPlayParameterOverride whose ApplyTo is 0x00C20580); the result is the CSoundEvent the event set hands out.
// Callees: PKCProtectionInstance 0x00C0FFC0 / 0x00C0FFE0 over g_soundSystemLock; CSoundPlayParameters() 0x00C1BD10, Initialise
//   0x00C1BC90, the getters 0x00C1B9C0..0x00C1BB00 (hand595's spellings; GetStreamed 0x00C1BAE0 = bit 1 of +2, SetStreamed's
//   mirror) and SetPriority 0x00C1BBC0; CSoundPlayParameterOverride::ApplyTo 0x00C20580; CSoundEventManager::CheckExisting
//   0x00C11230 (finds a live event of the same sample/driver/group/emitter through the +0x1F4 map: stops it when inaudible,
//   restarts it when pending or interruptible and the priority allows; 0 refuses the play) and AcquireEvent 0x00C11F00 (landed
//   as a void OnKey: it returns the event set's free slot, after UpdateItems and stealing below `priority`; NAME_FIXES);
//   rand through the msvcrt import 0x01440124; SPKPlaybackRequest() 0x00C108A0; CPKVoiceParams track bits 0x00C27B70 /
//   0x00C27B80 / 0x00C27B90 (bits 0..2 of +0x44, which CSoundEvent::Initialise turns into its +0xAE track flags);
//   CSoundEvent::Initialise 0x00C21C20 (16 arguments) and IsActive 0x00C20840.
// Shape: the chance tests are written as retail branches them (`!(x <= 0)`: `test ah,41h ; jnp`; `!(x < chance)`:
//   `test ah,5 ; jnp`), nested so the three refusals share the closing `return 0` block; the bool getters feed `long`
//   parameters (`movzx`); the random spread is `rand() * 2` in its own float, then `* 1/32767 - 1` in a second local,
//   then `* GetPan()` (one expression folds 2 * 1/32767 into one constant and calls GetPan first).
extern "C" __declspec(dllimport) int __cdecl rand(void);
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_LIBPK_EXISTING_EVENT_PASS33
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_C3DVECTOR
#include "libpk/CPKVoiceParams.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;

#include "libpk/CSoundEventManager.h"

CSoundEvent* CSoundEventManager::StartEvent(CSample* sample, const CSoundPlayParameters* source, long flags, CDriver* driver,
                                            const CPKVoiceParams* voice, long* eventId)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    CSoundPlayParameters params;
    if (source)
        params = *source;
    else
        params.Initialise();
    voice->Overrides.ApplyTo(params);
    if (!(params.GetProbability() <= 0.0f)) {
        float chance = (float)rand() * (1.0f / 32767.0f);
        if (!(params.GetProbability() < chance)
            && CheckExisting(reinterpret_cast<CSoundSample*>(sample), reinterpret_cast<long>(driver),
                             params.GetGroup(), voice->EmitterId, params.GetInterruptable(), params.GetPriority())) {
            if (params.GetPriority() == 0)
                params.SetPriority(1);
            CSoundEvent* event = AcquireEvent(params.GetPriority());
            if (!event)
                return 0;
            SVoiceLevels levels;
            levels.Gain = params.GetGain();
            float r = (float)rand() * 2.0f;
            float t = r * (1.0f / 32767.0f) - 1.0f;
            float spread = t * params.GetPitchVar();
            levels.Pitch = params.GetPitch() + spread;
            levels.GainSendFaders = params.GetGainSendFaders();
            levels.PitchSendFaders = params.GetPitchSendFaders();
            levels.VoiceGain = voice->Gain;
            levels.VoicePitch = voice->Pitch;
            SPKPlaybackRequest request;
            request.Is3D = voice->Is3D;
            request.Pan = voice->Pan;
            request.MaxDistance = params.GetMaxDist();
            request.MinDistance = params.GetMinDist();
            request.Position = voice->Position;
            request.m_userData = voice->Unrecovered48;
            request.m_callback = voice->Unrecovered4c;
            SEventKey key;
            key.m_delay = params.GetLoopCount();
            key.m_flags = flags;
            long id = eventId ? *eventId : m_nextId++;
            event->Initialise(this, id, voice->UserData, params.GetPriority(), sample, driver, params.GetGroup(), voice->EmitterId,
                              params.GetInterruptable(), &request, &key, &levels, voice->GetTrackBit0(), voice->GetTrackBit1(),
                              voice->GetTrackBit2(), params.GetStreamed());
            return event->IsActive() ? event : 0;
        }
    }
    return 0;
}
