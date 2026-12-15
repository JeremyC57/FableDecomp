// CSoundPlayParameterOverride::CSoundPlayParameterOverride() -- no parameter overridden: the override mask (dword) and the gain / pitch send-fader masks (two words) zeroed, then the parameter record at +8 built by its out-of-line constructor
// Leaf: ??0CSoundPlayParameterOverride@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C203A0, length 27 bytes.
// Callees: CSoundPlayParameters::CSoundPlayParameters 0x00C1BD10.
// Identity (descriptive; libpk has no PDB or RTTI, no name in Ego_r / FableWin / Ego_d): the constructor of the 28-byte override record
//   whose setters follow it at once (SetGain 0x00C203C0, SetPitch 0x00C203E0, ... ApplyTo 0x00C20580, all landed as
//   CSoundPlayParameterOverride: libpk/CSoundPlayParameterOverride.h, descriptive_names.tsv). CPKVoiceParams holds it at +0 (Overrides,
//   0x1c bytes) and builds it here (0x00C10A30, 0x00C266E0, 0x00C44AB0). Was the placeholder CMessageListOwner_00c203a0 (advisor kit r10).
// The manifest label (CAtmosProcess::CAtmosProcess) is propagated.
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#include "libpk/CSoundPlayParameterOverride.h"

CSoundPlayParameterOverride::CSoundPlayParameterOverride()
    : WhichParams(0), WhichGainSendFaders(0), WhichPitchSendFaders(0)
{
}
