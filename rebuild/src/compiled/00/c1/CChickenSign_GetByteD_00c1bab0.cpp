// CSoundPlayParameters::GetPitchSendFaders() const -- returns the PitchSendFaders byte at +0x3 of the packed parameter record, widened to 16 bits
// Leaf: ?GetPitchSendFaders@CSoundPlayParameters@@QBEGXZ
// C32X s2ci respell (2026-12-12): GetGroup -> GetPitchSendFaders, on the shared libpk header. Ego_r PDB: LHA::CEventPlayOptions has WhichParams,
//   WhichGainSendFaders, WhichPitchSendFaders, then Params (LHA::CResourceOptions: ... GainSendFaders, PitchSendFaders (ushort), Group (uint) ...).
//   The override record's second 16-bit mask (+6) pairs with this accessor (CMaskedChickenSign::MergeByteD 0x00C27D80, Codex pass 32
//   CSoundPlayParameterOverride::ApplyTo 0x00C20580), so it is the PitchSendFaders read; Group is the 32-bit field read at 0x00C1BAC0.
// Vendor naming V2 (plan phase 1, one address, one name): 0x00C1BAB0 ?GetGroup@CSoundPlayParameters@@QBEGXZ (was ?GetByteD@CChickenSign@@QBEGXZ)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C1BAB0, 6 bytes: movzx ax, byte ptr [ecx+3] ; ret
// Callers that bind it: CSoundEventManager::StartEvent 0x00C12940 and CMaskedChickenSign::MergeByteD 0x00C27D80 (reloc_bindings).
//   The catalog's "CTCInventoryBase::GetCanItemBeQuickAssigned" is a propagated label; CSoundPlayParameters is the landed descriptive
//   family name of the libpk packed 20-byte parameter record (no PDB covers libpk).
// Shape: an unsigned char member returned as unsigned short gives the 16-bit `movzx ax`.
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameters.h"

unsigned short CSoundPlayParameters::GetPitchSendFaders() const
{
    return PitchSendFadersCode;
}
