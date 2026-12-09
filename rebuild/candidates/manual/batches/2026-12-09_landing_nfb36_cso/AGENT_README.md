# run cso (agent NFB36, 2026-12-09): the CSalOutput destructor pair -- ??1CSalOutput 0x00C56E60 and ??_GCSalOutput 0x00C572D0 (brief item 3, the CSalOutput leads)

**Needs at landing:**
- HEADERS/engine/CSalOutputKS.h (B's header): one add-only default-off guard, FABLE_RETAIL_CSALOUTPUTKS_OUTPUT_DTOR_DECL_ONLY, around `inline CSalOutput::~CSalOutput(){}`
  (the KSPIN_DTOR_DECL_ONLY pattern next to it). ppid: 137 includers same with the macro off; 72 includers regraded PASS.
- **T3_REWRITE.tsv** (exact old and new text of both nf404 lines): drops 0x00C56E60 and the pair ??1T = ??1CSalOutput; 0x00C5D570 / 0x00C5D5B0 stay open.
  land_check holds 0x00C56E60 until it is applied.
- TABLE_CHANGES: 1 add (??1CSalOutput 00c56e60 witness 00c572d0). SELF_SYMBOLS: 2 new lines. relabel: 2. DESCRIPTIVE_NAMES: 2 new lines (no line at HEAD for
  either address). CATALOG_CHANGES: Module only (00c56e60 _global -> CSalOutput, 00c572d0 CVtable_012b8dd0 -> CSalOutput); no flag change.
- Tracker: 00c56e60, 00c572d0 standin -> agree_descriptive. **Base:** wt_BEH69 = b88be74589; not stacked (touches nothing of a3d / sld).

| row | self (old -> new) | change |
|---|---|---|
| 0x00C56E60 | `??1T@@QAE@XZ` -> `??1CSalOutput@@UAE@XZ` | pick-any reference form (0x00C3C830 precedent) on engine/CSalOutputKS.h; local struct T gone |
| 0x00C572D0 | `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z` -> `??_GCSalOutput@@UAEPAXI@Z` | thin row on the ctor unit 0x00C572F0 (0x00C573C0 / 0x00C56E40 precedent), defining the new opt-in first |
| 0x00C572F0 | unchanged `??0CSalOutputDs@@QAE@XZ` | defines the opt-in: its ??_GCSalOutput copy becomes retail's 30 bytes (was a 31-byte copy) |
| 0x00C5ED90 | unchanged `??0CSalOutputKS@@QAE@XZ` | the same opt-in, for its own ??_GCSalOutput copy |
| 0x00C573C0 | unchanged `??_GCSalOutputDs@@UAEPAXI@Z` | source unchanged; in the run because it includes the 0x00C572F0 unit (regraded, pk EQ) |

## Names
- ??1CSalOutput: one source, GameCODA SDK 2.10 (SalOutputDs / KS / MM / Null.obj, 7 bytes byte-identical); also T3 nf404's identity and the unwind funclet 0x012162B0.
  The body stores ??_7CCodaObjectBase (0x012B5868): ~CSalOutput's own vptr store is dead under the inlined root destructor.
- ??_GCSalOutput: slot-position (slot 0 of the CSalOutput vftable 0x012B8DD0, whose slot 4 is the CSalOutput default 0x00C572C0); SDK body 31 bytes, retail 30.

## Not clean / inferred / for the coordinator
- Inferred: retail's GameCODA build had ~CSalOutput out of line where the SDK 2.10 header defines it inline (retail's ??_GCSalOutput calls it; its copy at
  0x00C56E60 sits in the CSalOutputDsReverb block, not the Ds one). The opt-in is scaffolding per TU, as KSPIN_DTOR_DECL_ONLY is.
- 0x00C5ED90 is the KS constructor; it joins the run only for its ??_GCSalOutput copy (otherwise a 31-byte copy NEQ at the newly bound 0x00C572D0). Leaf unchanged.
- The grade's "new" view compiles 0x00C573C0 against the worktree's HEAD 0x00C572F0 (PK_MAIN_RUN NEQ line); the after sandbox and pkland are the landing view (EQ).
- Tooling: a header overlay of engine/CSalOutputKS.h alone does not compile (it includes KernelStreaming.h / CodaEnvironment.h by bare name); qc and grade used a
  symlink copy of rebuild/include (x/csohov). At the landed path it compiles as is (after sandbox, breg).
- Tests unchanged (HEAD standalone tests; 0x00C56E60's prints its pass line, 0x00C572D0's models the stand-in).
- Not in this run (left for a later one): the 0x00C56EC0 respell to CSalWaveFormatExtensible and the 0x012B8ED4 class cut.

## Gates
evidence/GATES.txt.
