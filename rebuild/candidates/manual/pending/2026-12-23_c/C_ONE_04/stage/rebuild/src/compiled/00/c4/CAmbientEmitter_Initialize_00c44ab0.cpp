// CAmbientEmitter::GetAdjustedVolume() -- the emitter's volume after the gain send faders that its definition asks for
// Leaf: ?GetAdjustedVolume@CAmbientEmitter@@QAEMXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C44AB0, 134 bytes (`ret`).
// Callees: CSoundPlayParameterOverride 0x00C203A0 and CSoundPosition 0x00C20390 (the shared inline constructor of CPKVoiceParams),
//   CAmbientDef::ApplyTo 0x00C383D0, CAmbientEmitter::GetVolume 0x00C44A90, CSoundPlayParameterOverride::GetGainSendFaders 0x00C27BC0,
//   CAudioParamBlock::GetGain 0x00C0B420, whose result is the result here.
// Names: descriptive (libpk has no PDB); libpk/CAmbientEvent.h declares the function and 0x00C44DC0 multiplies its result.
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CPKVoiceParams.h"   // CAmbientDef::ApplyTo (0x00C383D0) fills the voice record

struct CAmbientDef {
    CPKVoiceParams& ApplyTo(CPKVoiceParams& params, bool alternate, bool withRange);   // 0x00C383D0 (descriptive, pass 33 kit g65)
};
#define FABLE_RETAIL_AMBIENT_GAIN_PASS33
#include "libpk/CAudioParamBlock.h"

struct CChain3 { unsigned char _pad[0x34]; CAudioParamBlock* Params; };   // renderer at +0x34
struct CChain2 { unsigned char _pad[4]; CChain3* m_p; };                       // +0x04
struct CChain1 { CChain2* m_p; };
struct CChain0 { CChain1* m_p; };
struct COwner  { CChain0* m_p; };

struct CAmbientEmitter {
    COwner*       m_pOwner;                 // +0x00
    CAmbientDef*  Definition;               // +0x04
    float GetVolume() const;                // 0x00C44A90
    float GetAdjustedVolume();
};

float CAmbientEmitter::GetAdjustedVolume()
{
    CPKVoiceParams params;
    Definition->ApplyTo(params, false, false);
    return m_pOwner->m_p->m_p->m_p->m_p->Params->GetGain(GetVolume(), params.Overrides.GetGainSendFaders(0));
}
