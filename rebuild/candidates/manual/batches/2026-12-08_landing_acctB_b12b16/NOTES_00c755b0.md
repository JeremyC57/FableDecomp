# 00c755b0 -- MATCHED (RELOCATION_MATCH, 2 grades: a0 + final), B12B run 16
## What made it match
The SDK form on the shared headers, first try: CFloatLongReverb::Create with the SDK opt-ins (FLOATREVERB_CREATE, CFLOATFILTER_APPLY_PASS23,
CFLOATLONGREVERB_CREATE, CFLOATLONGREVERBMODULE_CREATE, REVERBMATH_ORIGINAL_DS_FTOI_PASS26 -- all existing, no header change), the
token increments as their own statements after each use (retail increments after each module call), ds_ftoi for the one-second
sample count (its LIBPK_FTOL asm is the shared header's retail_asm, as the landed sibling CFloatEcho::Create 0x00C76AB0).
The old CReverbDiffuser::Allocate local-model drafts (callee-saved colouring residue) are superseded.
Self-check: vland strict RELOCATION_MATCH PASS, no WARN/RELOC_. vt PASS (FAIL without the per-module token increment).
Pick-any: pickany_vs_retail lists nothing; the TU also emits ?ds_ftoi@@YAHM@Z (COMDAT; the leaf does NOT reference it; the release build
inlines it, no retail address known -- same as the landed CFloatEcho::Create). New callee binding ?Create@CFloatLongReverbModule@@QAEXIAAPAXPAHH@Z
-> 0x00C89110 (not landed). Name: SDK one-source (sdk_exact, CODAApi.lib) -> no NAME_FIXES.

# 00c755b0 NOTES (B12B run 16)
Identity: ?Create@CFloatLongReverb@@QAEXPAVCReverbConstants@@AAPAXPAHAAH@Z (SDK sdk_exact, NF498 triage; bound by landed caller
CreateComponents 0x00C6A460). Old drafts (CReverbDiffuser::Allocate, local model) superseded by the SDK header engine/CFloatLongReverb.h.
Callees: CFloatFilter::Clear 0x00C744E0 (bound), CFloatLongReverbModule::Create 0x00C89110 (not landed; header opt-in declares it).
Form: sibling CFloatEcho::Create 0x00C76AB0 (ds_ftoi ORIGINAL_DS_FTOI_PASS26 = retail's fstp/fld/fistp).
Lessons (parked_retry1): residue was callee-saved colouring (this in edi from entry, config in ebp).

- Run 16 addendum: grade class retail_asm through the shared header (`// Retail-asm:` line added, 00C75612 fistp); payload/vland rerun PASS. Callee 0x00C89110 is landed as ?Create@CFloatLongReverbModule@@QAEXIAAPAXPAHH@Z (same spelling).
