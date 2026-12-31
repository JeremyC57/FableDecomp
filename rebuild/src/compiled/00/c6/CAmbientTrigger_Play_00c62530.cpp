// CAmbientTrigger::Play(CAmbientSource* source) -- (re)start the trigger's ambient sound: drop any playing voice, then if the source is audible pick a random offset inside the sound's minimum-distance sphere, place the voice at the source owner's position plus that offset with the source's volume, set the distance attenuation range (minimum / maximum minus the offset length), register the parameter block on the source's layer and play it, keeping the voice handle
// Leaf: ?Play@CAmbientTrigger@@QAEXPAVCAmbientSource@@@Z
// Naming (naming wave 21, DECISIONS_W20_RESOLVED): the play-parameter record is CPKVoiceParams (ctor 0x00C10A30; setters SetMinDistance 0x00C20480 / SetMaxDistance 0x00C204A0 / SetScale 0x00C20420, descriptive) and the table Play 0x00C13140 is called on is the landed CSoundEventManager (CSoundSystem+0x38, vtable 0x012B2748).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C62530, 354 bytes, thiscall `ret 4`, frameless (0x5c-byte frame).
// Identity: libpk ambient sound (no PDB / RTTI: descriptive names). `this` is the 0x18-byte CAmbientTrigger of the landed
//   CAmbientTrigger::UpdateVolume 0x00C624C0 (sound +0, handle +8, offset vector +0xC) and the argument its CAmbientSource
//   (GetVolume 0x00C46F40 is called on it, owner +0, registry layer +4); its siblings RemoveHandle 0x00C62500 and
//   GetHandleTable 0x00C62440 are the ones UpdateVolume / PlaceAt use. Method name descriptive. The catalog label
//   CItem_UpdateWeaponGeometry is propagated and wrong.
// Callees: CAmbientTrigger::RemoveHandle 0x00C62500 / GetHandleTable 0x00C62440; CAmbientSource::GetVolume 0x00C46F40;
//   CSoundPlayParameters::GetMinDist 0x00C1BA60 / GetMaxDist 0x00C1BA70 (the sound's play parameters at +8);
//   C3DVector::GetMagnitude 0x00C25970, operator+ 0x00C257E0 (__fastcall, hidden result in ecx); the 0x50-byte play
//   parameter block of the landed CSoundLoop_00c37840::Update 0x00C37840 (member ctors CSoundPlayParameterOverride
//   0x00C203A0 and SEventRecord 0x00C20390, inline scalar initialisers) and its setters 0x00C20480 / 0x00C204A0 /
//   0x00C20420 (float arguments: `fstp [esp]`); CAmbientDef::ApplyTo 0x00C383D0 (params, true, true);
//   CSoundEventManager::Play 0x00C13140 (sound, 0, &params) on the table GetHandleTable returns.
// Same-TU helpers (stand-ins, not graded here): the random point in a sphere 0x00C62370 (static, retail's private
//   convention: the hidden result pointer in esi, the radius on the stack, `ret 4` -- VC7.1 gives a same-TU
//   `static __declspec(noinline) __stdcall` exactly this, and its body here byte-matches retail) and the random
//   number SetLungedThisFrame 0x00C62350 (catalog name; defined earlier in the TU so the helper keeps theta on the x87
//   stack across the call, as retail does).
// Shape: the volume test is `if (GetVolume() <= 0.0f) return;` (`test ah,41h ; jnp`); the offset length is a float homed
//   in the dead argument slot; the table returned by GetHandleTable is the sound system (CHandleTable in UpdateVolume's
//   spelling, CSoundEventManager in Play's), hence the cast.
#include <math.h>
#pragma intrinsic(sin, cos, acos)
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_AMBIENT_DISTANCE_PASS33
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50
#include "libpk/CPKVoiceParams.h"
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_PLAY_ONE
#include "libpk/CSoundEventManager.h"
#include "libpk/CAmbientSource.h"
#define FABLE_RETAIL_CAMBIENTTRIGGER_LIFETIME
#define FABLE_RETAIL_CAMBIENTTRIGGER_PLAY_ONE
#include "libpk/CAmbientTrigger.h"

C3DVector __fastcall operator+(const C3DVector& a, const C3DVector& b);   // 0x00C257E0
extern "C" __declspec(dllimport) int __cdecl rand();   // IAT __imp__rand 0x01440124
extern float g_scale_0129c81c;
__declspec(noinline) float SetLungedThisFrame()         // 0x00C62350 (same TU)
{
    return (float)rand() * g_scale_0129c81c;
}

struct CAmbientSoundDef_00c62530 {
    unsigned char _pad[8];
    CSoundPlayParameters Params;                        // +0x08
};
struct CAmbientDef {
    CPKVoiceParams& ApplyTo(CPKVoiceParams& params, bool alternate, bool withRange);   // 0x00C383D0 (descriptive, pass 33 kit g65)
};

static __declspec(noinline) C3DVector __stdcall GetRandomPointInSphere(float radius)
{
    float phi = SetLungedThisFrame() * 6.28318548f;
    float theta = (float)acos(SetLungedThisFrame() * 2.0f - 1.0f);
    float r = SetLungedThisFrame() * radius;
    C3DVector point((float)sin(theta) * (float)cos(phi) * r, (float)cos(theta) * (float)sin(phi) * r, (float)cos(theta) * r);
    return point;
}

void CAmbientTrigger::Play(CAmbientSource* source)
{
    RemoveHandle(source);
    if (source->GetVolume() <= 0.0f)
        return;
    CPKVoiceParams params;
    *reinterpret_cast<C3DVector*>(m_offset) = GetRandomPointInSphere(reinterpret_cast<CAmbientSoundDef_00c62530*>(m_soundId)->Params.GetMinDist());
    float distance = reinterpret_cast<const C3DVector*>(m_offset)->GetMagnitude();
    params.Position.Position = ::operator+(*reinterpret_cast<const C3DVector*>(m_offset), *reinterpret_cast<const C3DVector*>(source->m_pOwner->m_position));
    params.Position.Relative = false;
    params.Gain = source->GetVolume();
    params.EmitterId = source->m_pOwner->m_emitterId;
    params.Is3D = 1;
    params.SetMinDistance(reinterpret_cast<CAmbientSoundDef_00c62530*>(m_soundId)->Params.GetMinDist() - distance);
    params.SetMaxDistance(reinterpret_cast<CAmbientSoundDef_00c62530*>(m_soundId)->Params.GetMaxDist() - distance);
    params.SetScale(1.0f);
    static_cast<CAmbientDef*>(source->m_pDefinition)->ApplyTo(params, true, true);
    m_handle = reinterpret_cast<CSoundEventManager*>(GetHandleTable(source))->Play(m_soundId, 0, &params);
}
