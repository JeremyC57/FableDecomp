// PKCDeferredBank::ApplyTo(PKCPlaybackState& state, bool alternate, bool withRange) -- libpk: apply the template's base flag patch, then its normal or alternate patch, optionally copy its two range words; return the state
// Class (naming wave 13, owner decision 2026-11-01): PKCDeferredBank, the libpk deferred-bank object whose third vtable is
//   0x012B29F8 (built by 0x00C14E40, destroyed by 0x00C14F90); descriptive, libpk has no RTTI and no class strings.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C14A80, 76 bytes (+ int3 padding), __fastcall `ret 0Ch`, returns the state reference.
// Identity: libpk (0x00C08AE0..0x00C40000: no PDB, no RTTI; every name here is descriptive). The three 12-byte members at
//   +0x78 / +0x84 / +0x90 are one flag-patch class (vtable 0x012B4630, set by its ctor 0x00C2C6B0: vptr + four zeroed
//   words) whose ApplyTo(state) @ 0x00C2C670 merges its two (bits, mask) word pairs into the state through 0x00C27D40 /
//   0x00C27D80 and returns the state. Only caller: 0x00C2C7B0, which forwards (state, alternate, withRange) to the
//   template at its +4 and then applies its own patch at +0x38. The catalog's "pair<CCharString, C3DMeshVolume>"
//   constructor label is propagated (no string or mesh volume is touched).
// Callee: PKCFlagPatch::ApplyTo(PKCPlaybackState&) const @ 0x00C2C670 (three calls; results dropped).
// Shape: an if/else of two ApplyTo calls: VC7.1 hoists the shared `push state` above the test and merges the calls
//   (a `(alternate ? AlternatePatch : NormalPatch).ApplyTo(state)` ternary selects `this` before the push).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c14a80 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?ApplyTo@PKCDeferredBank@@QAEAAUCPKVoiceParams@@AAU2@_N1@Z
// Flags: /O2 /Oy /W3
// Descriptive: Base and alternate patch selection, then optional range stores at +48/+4c in the 80-byte voice record.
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

CPKVoiceParams& PKCDeferredBank::ApplyTo(CPKVoiceParams& params,bool alternate,bool withRange)
{
    BasePatch.ApplyTo(params);
    if (alternate)
        AlternatePatch.ApplyTo(params);
    else
        NormalPatch.ApplyTo(params);
    if (withRange) {
        params.Unrecovered48=RangeStart;
        params.Unrecovered4c=RangeEnd;
    }
    return params;
}
