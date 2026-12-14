// CSoundPlayParameters::SetGainSendFaders(unsigned short value) -- stores the 16-bit word field at +0x6 of the packed parameter record
// Vendor naming wave V1 (one address, one name): 0x00C1BBE0 ?SetGainSendFaders@CSoundPlayParameters@@QAEXG@Z (was ?SetWordC@CChickenSign@@QAEXG@Z)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C1BBE0, 12 bytes: mov ax,[esp+4] ; mov [ecx+6],ax ; ret 4
// Naming (sweep1, 2026-10-25): was landed as a fake `__fastcall` CThingImpl::SetCurrentMapNumber(void* edx_unused,
//   short) (catalog CThing::SetCurrentMapNumber, propagated); now the plain thiscall member it is (ecx = this, the
//   value on the stack, `ret 4`);
//   descriptive (no PDB covers the libpk library). The record is the packed 20-byte parameter record the landed
//   CSoundPlayParameters::Init 0x00C1BC90 resets through its setters (SetWordC 0x00C1BBE0 = +6, SetByteD 0x00C1BBF0 = +3) and
//   whose accessors the landed CMaskedChickenSign rows (GetWordC 0x00C27BC0, SetByteD 0x00C27BF0, MergeWordC 0x00C27D40,
//   MergeByteD 0x00C27D80) declare as `unsigned short GetWordC() const // 0x00C1BAA0`, `void SetWordC(unsigned short)
//   // 0x00C1BBE0` and `void SetByteD(unsigned char) // 0x00C1BBF0` (FINDINGS chunk 435, agent435 NOTES). The class
//   name CSoundPlayParameters is the landed family name (see NOTES.md: it is a propagated game name; owner item).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c1bbe0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?SetGainSendFaders@CSoundPlayParameters@@QAEXG@Z
// Flags: /O2 /Oy /W3
// Descriptive: field positions from libpk shared play parameters and 00C20580.
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameterOverride.h"

void CSoundPlayParameters::SetGainSendFaders(unsigned short value)
{
    GainSendFadersCode=value;
}
