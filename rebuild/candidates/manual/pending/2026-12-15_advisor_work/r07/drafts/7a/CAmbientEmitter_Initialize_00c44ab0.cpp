// CAmbientEmitter::Initialize() -- build a default voice record (CPKVoiceParams), let the emitter's definition fill it (ApplyTo(record, false,
//   false)), then hand the emitter volume and the record's gain send-fader mask for fader 0 to the target at the end of the owner chain
// Leaf: ?Initialize@CAmbientEmitter@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C44AB0, 134 bytes (`ret`).
// Callees: CSoundPlayParameterOverride::CSoundPlayParameterOverride 0x00C203A0 and CSoundPosition::CSoundPosition 0x00C20390 (the shared
//   inline CPKVoiceParams constructor, libpk/CPKVoiceParams.h FIELDS_P50), CAmbientDef::ApplyTo 0x00C383D0, CAmbientEmitter::GetVolume
//   0x00C44A90, CSoundPlayParameterOverride::GetGainSendFaders 0x00C27BC0, CTarget::Apply 0x00C0B420.
// Port (RULINGS Q4 7a, advisor draft, NOT GATED): the landed text passed a 0x50-byte SInputSnapshot model to ApplyTo through a
//   reinterpret_cast; this text builds the real CPKVoiceParams record, so the cast is gone (fg RELOCATION_MATCH). Blocked on the
//   0x00C203A0 class respell (its landed self is the placeholder ??0CMessageListOwner_00c203a0@@QAE@XZ; see FINDINGS.tsv).
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CPKVoiceParams.h"   // CAmbientDef::ApplyTo (0x00C383D0) fills the voice record

struct CAmbientDef {
    CPKVoiceParams& ApplyTo(CPKVoiceParams& params, bool alternate, bool withRange);   // 0x00C383D0 (descriptive, pass 33 kit g65)
};
struct CTarget {
    void Apply(float turn, unsigned short pressed);  // 0x00C0B420
};
struct CChain3 { unsigned char _pad[0x34]; CTarget* m_pRenderer; };   // renderer at +0x34
struct CChain2 { unsigned char _pad[4]; CChain3* m_p; };                       // +0x04
struct CChain1 { CChain2* m_p; };
struct CChain0 { CChain1* m_p; };
struct COwner  { CChain0* m_p; };

struct CAmbientEmitter {
    COwner*       m_pOwner;                 // +0x00
    CAmbientDef*  Definition;               // +0x04
    float GetVolume() const;                // 0x00C44A90 ?GetVolume@CAmbientEmitter@@QBEMXZ (chunk 687, descriptive; naming wave 20: `this` is the libpk ambient emitter, the member name Initialize stays descriptive)
    void Initialize();
};

void CAmbientEmitter::Initialize()
{
    CPKVoiceParams params;
    Definition->ApplyTo(params, false, false);
    m_pOwner->m_p->m_p->m_p->m_p->m_pRenderer->Apply(GetVolume(), params.Overrides.GetGainSendFaders(0));
}
