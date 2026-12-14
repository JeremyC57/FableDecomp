// CQuadHolder::GetPitch(const CVoiceContext* context) const -- the voice's pitch scaled through the channel's parameter block (CAudioParamBlock::GetPitch with the voice's pitch mask)
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C34410, 40 bytes, __fastcall `ret 4`, result in st0. Descriptive name (no PDB
//   covers this library): the catalog's `Graphics_MultiplyFloatParams` is a description. Twin of the gain row 0x00C34440.
// Callee: CAudioParamBlock::GetPitch(float value, unsigned short mask) 0x00C0B130 (agent431 model; `ret 8`, st0 result),
//   reached through context +4 -> +0x34.
// Shape: the product (`fld [+38h] ; fmul [+34h]`) is a named local, spilled through the push-ecx slot and pushed from
//   ecx after the mask; the product written inline in the call pushes it straight from st0 (35 bytes).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c34410 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
