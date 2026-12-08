# Agent NFB2 (2026-12-08): the SalSw stand-in respell wave (FABLE_ROOT wt_BEH69 at f2c46faf55, read-only)

## Count: 0 rows handed back for landing; 5 rows staged and graded, all HELD on R-NFB2-1: held/bufstage (4 CSalSwBuffer definers, MATCH PASS strict) + held/voice (0x00C5AF50 ProcessSilence, RELOCATION_MATCH PASS strict); 0x00C5B300 / 0x00C5B480 not attempted (context)

## Landing order
Nothing lands from NFB2 now. After a ruling on R-NFB2-1:
- (a) wave: one landing unit = CLOSURE.tsv's rows in stacked runs (buffer definers incl. held/bufstage -> queue / source definers ->
  forced flips + static-storage rows + ctor with D-NFB1-1 -> public users -> the three voice rows -> H-NFB1-1), with engine/CSalBaseVoice.h
  added to the header set (H-NFB2-1) and R-NFB2-3 decided for 0x00C3E4C0. Estimate 3-4 agent contexts.
- (b) aliases: voice alone first (frees B's 0x00C5B7C0), the wave later.

## B's 0x00C5B7C0 RELOC_NAME warnings after NFB2
Unchanged from NFB1: 4 of 7 remain -- 0x00C5B480 ProcessSamples, 0x00C5B300 SetNextPlayBuffer, 0x00C5AF50 ProcessSilence (held here),
and GetDesc 0x00C3C4A0 (B's accepted pre-existing alias). NFB2 clears none.

## reloc_bindings lines deleted or respelt
None (nothing handed back for landing). Wave-time deletes: held/bufstage/TABLE_CHANGES.tsv, NAME_FIXES.tsv.

## Header opt-ins added
None. (held/bufstage uses existing macros FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS, FABLE_RETAIL_CSALSWBUFFER_ISEMPTY,
FABLE_RETAIL_CSALSW_UPDATE_PASS30.) Requested: H-NFB2-1 (engine/CSalBaseVoice.h, outside this brief's set).

## Other findings
- FABLE_RETAIL_CSALSWBUFFER_STATIC_CTOR_PASS30 appears only in engine/CSalSwBuffer.h: no landed TU defines m_ProcessBuffer / m_FormatBuffer
  yet, so the four static-storage rows (01224c00 / 01224be0 / 0122ae50 / 0122ae40) are new authoring under (a), not a respell.
- SDK pins added: InitPlay@CSalSwBaseVoice calls ?InitPlay@CSalBaseVoice@@MAEXXZ (= retail 0x00C59860, self ?Reset@CCodaVoice); the SDK
  release ctor has no EH funclets and its static atexit dtors inline the CCodaObjectBase vptr store, so 0x00C3F3D0 / 0x00C3E4C0 are pinned
  only by C++ semantics (base-subobject and m_PlayBuffer member unwinds), not by an SDK relocation.
- engine/CSalBaseVoice.h already declares the virtual dtor and InitPlay; it lacks only the default ctor (H-NFB2-1).
- Voice ports need FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23 (six-channel m_asHistory) for retail offsets past +0x124.

## Learned
- NFB1's census keyed on spellings undercounts a respell wave: build the closure by address from the retail code references
  (objdump of .text, map each reference to its manifest function and landed row; runs/buf/evidence/RETAIL_REFS_BY_FUNCTION.txt) and
  from the SDK object relocations (all CODAApi.lib members), then iterate siblings (a ported user must spell every callee of its class).
- Access in the SDK decides self flips: a private / protected static can only be emitted by a member TU, so its users are members.
- The SDK pins identities cheaply: function size (COMDAT section length) = retail length for Add / Remove / ZeroChannel / Invalidate /
  Validate / SetSize / MoveFrom / ctor / Advance / ConvertSampleRate / InitPlay / SetPlayCursor / SetPlayBuffer / UpdatePlayBuffer, and the
  SDK caller set of each = the retail caller set.
- CODAApi.lib members extract as `.\Release\X.obj` (dot-leading names, hidden from ls / globs): rename after `llvm-ar x`.
- A new production-linked test needs a `// Pass:` line when the catalog pattern was something else (INIT_B_OK on 0x00C5CEA0).
