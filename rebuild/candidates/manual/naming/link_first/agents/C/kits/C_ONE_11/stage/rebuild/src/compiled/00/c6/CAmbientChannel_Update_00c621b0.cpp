// CAmbientChannel::Update(CAmbientSource* source) -- keep one ambient channel's looping voice in step with its source: when the source is silent release the voice; when no voice plays start one (the 0x50-byte play-parameter block with the source's volume and owner id, priority 1, registered on the source's layer, placed at the owner's position) and keep its handle; otherwise move the playing voice to the owner's position and set its volume
// Leaf: ?Update@CAmbientChannel@@QAEXPAVCAmbientSource@@@Z
// Naming (naming wave 21, DECISIONS_W20_RESOLVED): the play-parameter record is CPKVoiceParams (ctor 0x00C10A30; setters SetMinDistance 0x00C20480 / SetMaxDistance 0x00C204A0 / SetScale 0x00C20420, descriptive) and the table Play 0x00C13140 is called on is the landed CSoundEventManager (CSoundSystem+0x38, vtable 0x012B2748).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C621B0, 363 bytes, thiscall `ret 4`, frameless (0x5c-byte frame).
// Identity (descriptive; libpk ambient sound, no PDB / RTTI): `this` is the 8-byte CAmbientChannel of the landed ctor
//   0x00C62120 ({sound id +0, handle +4 = -1}); the argument is the CAmbientSource (GetVolume 0x00C46F40, owner +0 with
//   id +0xC and position +0x14, registry layer +4). The only caller is the source's per-channel functor 0x00C46F60
//   (`channel->Update(m_source)`). The sibling of CAmbientTrigger::Play 0x00C62530 (same parameter block and callees).
//   The catalog label CItem_ProcessPendingEffects is propagated and wrong.
// Callees (landed bindings, reloc_bindings.tsv): CAmbientSource::GetVolume 0x00C46F40; 0x00C62180
//   CSoundEventManager::Play 0x00C13140; the sound system's virtual slots 27 (+0x6C, position) and 25
//   (+0x64, volume).
// Shape: the volume is fetched once (homed in the dead argument slot); `if (volume <= 0.0f)` gives `test ah,41h ; jp`
//   over the release; the moved-voice position is a zeroed C3DVector local filled member by member from the owner
//   (owner pointer in eax, `[eax+14h]`..; a whole-struct assignment gives `add ecx,14h` + block copy, as the play arm's
// The play parameters are CPKVoiceParams (libpk/CPKVoiceParams.h) with its inline constructor (the overrides 0x00C203A0, the position 0x00C20390); CSoundPlayParameterOverride::SetProbability 0x00C20420 is called by its landed name SetScale, SetLoopCount is 0x00C20440.
// The sound system is the CSoundEventManager that GetHandleTable 0x00C62150 returns: slot 27 is EventSet3DPos, slot 25 EventSetGain. The channel is stopped by ReleaseHandle 0x00C62180.
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50
#include "libpk/CPKVoiceParams.h"
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_PLAY_ONE
#include "libpk/CSoundEventManager.h"
#include "libpk/CAmbientSource.h"
#define FABLE_RETAIL_CAMBIENTTRIGGER_LIFETIME
#include "libpk/CAmbientTrigger.h"

struct CAmbientDef {
    CPKVoiceParams& ApplyTo(CPKVoiceParams& params, bool alternate, bool withRange);   // 0x00C383D0 (descriptive, pass 33 kit g65)
};

void CAmbientChannel::Update(CAmbientSource* source)
{
    float volume = source->GetVolume();
    if (volume <= 0.0f) {
        ReleaseHandle(source);
        return;
    }
    long handle = m_handle;
    if (handle < 0) {
        CPKVoiceParams params;
        params.Gain = volume;
        params.EmitterId = source->m_pOwner->m_emitterId;
        params.Is3D = 1;
        params.SetScale(1.0f);
        params.Overrides.SetLoopCount(-1);
        static_cast<CAmbientDef*>(source->m_pDefinition)->ApplyTo(params, false, true);
        params.Position.Position = *reinterpret_cast<const C3DVector*>(source->m_pOwner->m_position);
        params.Position.Relative = false;
        m_handle = reinterpret_cast<CSoundEventManager*>(GetHandleTable(source))->Play(m_soundId, 0, &params);
    } else {
        LHA::CVector position;
        position.X = source->m_pOwner->m_position[0];
        position.Y = source->m_pOwner->m_position[1];
        position.Z = source->m_pOwner->m_position[2];
        reinterpret_cast<CSoundEventManager*>(GetHandleTable(source))->EventSet3DPos(handle, position);
        reinterpret_cast<CSoundEventManager*>(GetHandleTable(source))->EventSetGain(m_handle, volume);
    }
}
