// CPKVoiceParams::SetMaxDistance(float value) -- the sound's maximum distance (range maximum minus the listener distance): store the value through the record's +8 slot (0x00C1BBA0) and set flag bit 8 of the record's first word
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C204A0 (thiscall, `ret 4`).
// Naming (naming wave 21, DECISIONS_W20_RESOLVED / chunk 687): a setter of the libpk voice play-parameter record CPKVoiceParams (ctor 0x00C10A30);
//   CAmbientTrigger::Play 0x00C62530 passes the sound's maximum distance (range maximum minus the listener distance) (`fstp [esp]`: a float). Was landed as a CBrainOutput::SetAsPumpCombatActions stand-in
//   (propagated). Descriptive (libpk, no PDB): the slot callee 0x00C1BBA0 is named by its address (the landed callers bind it under several
//   stand-in spellings).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c204a0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?SetMaxDistance@CPKVoiceParams@@QAEXM@Z
// Flags: /O2 /Oy /W3
// Descriptive: existing voice method, LHA event option and typed packed receiver.
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50
#include "libpk/CPKVoiceParams.h"

void CPKVoiceParams::SetMaxDistance(float value)
{
    Overrides.Params.SetMaxDist(value);
    Overrides.WhichParams |= 0x8;
}
