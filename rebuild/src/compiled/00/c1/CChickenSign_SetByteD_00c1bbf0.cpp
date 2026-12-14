// CSoundPlayParameters::SetPitchSendFaders(unsigned char value) -- stores the byte field at +0x3 of the packed parameter record
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C1BBF0, 10 bytes: mov al,[esp+4] ; mov [ecx+3],al ; ret 4
// Naming (sweep1, 2026-10-25): was landed as the global module "EnableNavigator" over a C00c1bbf0::M stand-in (catalog
//   _global::SetMember_byte0x3_00c1bbf0, manifest CTCPhysicsNavigator::EnableNavigator, propagated; its "// Leaf:
//   EnableNavigator" named no symbol of its object);
//   descriptive (no PDB covers the libpk library). The record is the packed 20-byte parameter record the landed
//   CSoundPlayParameters::Init 0x00C1BC90 resets through its setters (SetWordC 0x00C1BBE0 = +6, SetPitchSendFaders 0x00C1BBF0 = +3) and
//   whose accessors the landed CMaskedChickenSign rows (GetWordC 0x00C27BC0, SetPitchSendFaders 0x00C27BF0, MergeWordC 0x00C27D40,
//   MergeByteD 0x00C27D80) declare as `unsigned short GetWordC() const // 0x00C1BAA0`, `void SetWordC(unsigned short)
//   // 0x00C1BBE0` and `void SetPitchSendFaders(unsigned char) // 0x00C1BBF0` (FINDINGS chunk 435, agent435 NOTES). The class
//   name CSoundPlayParameters is the landed family name (see NOTES.md: it is a propagated game name; owner item).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c1bbf0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?SetPitchSendFaders@CSoundPlayParameters@@QAEXG@Z
// Flags: /O2 /Oy /W3
// Descriptive: field positions from libpk shared play parameters and 00C20580.
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameterOverride.h"

void CSoundPlayParameters::SetPitchSendFaders(unsigned short value)
{
    PitchSendFadersCode=(unsigned char)value;
}
