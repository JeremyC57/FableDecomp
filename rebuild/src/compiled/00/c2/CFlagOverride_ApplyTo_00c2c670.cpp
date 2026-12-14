// PKCFlagPatch::ApplyTo(CSoundPlayParameterOverride& target) -- apply the override's two (mask, value) word pairs to a flag state: group A from +0x08/+0x0A, then group B from +0x04/+0x06; returns the target
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2C670, length 64 bytes (57 + int3 padding), __fastcall, `ret 4`.
// Callers: the libpk object at 0x00C14A80 (overrides at +0x78 and +0x84 / +0x90 applied to its argument) and 0x00C2C7CF
//   (an override at +0x38), 0x00C383EF; all drop the result.
// Callees: the flag state's masked setters MergeGainSendFaders(mask, value) @ 0x00C27D40 and MergePitchSendFaders(mask, value) @ 0x00C27D80
//   (each ORs its lock word into the mask and merges `(current & locked) | (mask & value)` through the +0x08 member).
// Name: no PDB covers libpk; the names are descriptive (the catalog's `CClothingItem_ValidateGeometry` is propagated).
// Shape: `unsigned short` arguments are pushed zero-extended (`xor eax,eax ; mov ax,[esi+0Ah]`), the value before the mask
//   (right to left); the target reference is loaded into edi after the first two field loads and returned in eax.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   left opaque: ApplyTo is not virtual and calls none
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c2c670 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?ApplyTo@PKCFlagPatch@@QBEAAUCPKVoiceParams@@AAU2@@Z
// Flags: /O2 /Oy /W3
// Descriptive: field positions from libpk shared play parameters and 00C20580.
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50
#define FABLE_RETAIL_AMBIENT_EVENT_PASS32
#define FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#include "libpk/CAmbientEvent.h"

CPKVoiceParams& PKCFlagPatch::ApplyTo(CPKVoiceParams& params) const
{
    params.Overrides.MergeGainSendFaders(GainMask,GainValue);
    params.Overrides.MergePitchSendFaders(PitchMask,PitchValue);
    return params;
}
