// CSoundPlayParameterOverride::SetGainSendFaders(unsigned short mask, unsigned short value) -- record the word field's override mask (+4) and store the value in the embedded record (+8)
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C27BA0, 23 bytes (`ret 8`): mov ax,[esp+4] ; mov edx,[esp+8] ; mov [ecx+4],ax ;
//   push edx ; add ecx,8 ; call 0x00C1BBE0 ; ret 8.
// Naming (sweep1, 2026-10-25): was landed as a fake `__fastcall` vector_EWeaponClass_Umove(WVec* self, int edx, ...)
//   stand-in (catalog std::vector<EWeaponClass>::_Umove, propagated); descriptive (no PDB covers the libpk audio
//   library). It is the word twin of the landed CSoundPlayParameterOverride::SetByteD 0x00C27BF0 (same shape: the mask to +4
//   instead of +6, CSoundPlayParameters::SetGainSendFaders 0x00C1BBE0 instead of SetByteD 0x00C1BBF0), which declares this address as
//   `void SetGainSendFaders(unsigned short mask, unsigned short value)`; its callers are the landed MergeWordC 0x00C27D40
//   (0x00C27D6B) and 0x00C27D19 (FINDINGS chunk 435, agent435 NOTES). Now the plain thiscall member it is.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c27ba0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?SetGainSendFaders@CSoundPlayParameterOverride@@QAEXGG@Z
// Flags: /O2 /Oy /W3
// Descriptive: field positions from libpk shared play parameters and 00C20580.
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameterOverride.h"

void CSoundPlayParameterOverride::SetGainSendFaders(unsigned short mask,unsigned short value)
{
    WhichGainSendFaders=mask;
    Params.SetGainSendFaders(value);
}
