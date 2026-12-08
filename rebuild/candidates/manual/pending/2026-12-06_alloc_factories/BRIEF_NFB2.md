# Agent NFB2 (2026-12-08): the SalSw stand-in respell wave that holds account B's 0x00C5B7C0

**Owner (2026-12-08, via B's log, verbatim):** "any naming changes that block your work are a priority to work on immediately with a new agent
in their own workspace". You are that agent, after NFB1 (all three of its runs landed: `batches/2026-12-08_landing_nfb1_{c298,salsw_filter,
setfind_b2eb20}`). Your queue line is `PRIORITY nfb2` in `rebuild/candidates/manual/naming/NAME_FIXES_QUEUE.tsv` (ruling R-NFB1-1, the c298
README ruling 6). B's 0x00C5B7C0 already matches; it waits for its callees' selves to carry the GameCODA SDK spellings.

**Never touch an address that is in `rebuild/candidates/manual/UNMATCHED_ROWS.tsv`.** 0x00C5B7C0 is B's. You change only A's landed rows,
their selves, catalog labels and reloc_bindings lines. If a fix would need a B row, record it in RULINGS_NEEDED.tsv and move on.

## Environment
```
export S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentNFB2; W=$S/w23/wt_BEH69; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; cd $W
```
- `$W` (FABLE_ROOT) is at f2c46faf55 (NFB1 landed, B merged). It is yours alone now, but treat it as read-only: never write, build or `git`
  inside it; point every work directory (`LANDVERIFY_WORK`, sandboxes) under `$A`.
- env.sh exports `FABLE_VC71_VS2003=$S/wine/vc71rtm_vs2003` (the `Compiler = 'rtm-vs2003'` view, GOTCHAS 2026-12-08).
- **Wine pipe trap:** if `pgrep -x wineserver32` finds nothing, run `wine cmd /c exit </dev/null >/dev/null 2>&1` once before grading.
- **Disk:** about 3.5 GB free machine-wide. Keep `$A` small; delete object trees once a run is recorded. Never copy the worktree.

## Read
1. In this folder: `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF59.md` (respell / port method, gates, hand-back), `BRIEF_NFB1.md`, `README.md`.
2. `rebuild/candidates/manual/batches/2026-12-08_landing_nfb1_c298/README.md` (rulings 1-7) and its AGENT_HELD.tsv, AGENT_DEBT.tsv (D-NFB1-1),
   AGENT_HEADER_REQUESTS.tsv (H-NFB1-1), AGENT_NOTES.md; the `_salsw_filter` record.
3. NFB1's evidence (read only): `$S/w23/agentNFB1/runs/salsw_filter/evidence/VOICE_CASCADE_CENSUS.txt` (+ `_syms.txt`, 78 sources, the
   D:/U: symbol indices per landed source) and `SDK_RELOCS.txt` (the SDK release SalSwBaseVoice.obj relocations against retail's calls).
   NFB1's tools: `$S/w23/agentNFB1/tools/`. Copy what you use into `$A/tools/`. The shared gates are in `$S/w23/tools/`.

## Rules
- Everything in BRIEF_DEF59's "Rules you inherit": byte purity (no `__asm` / naked / `_emit`), shared headers with add-only opt-ins, strict
  headers + strict leaf. Names: the GameCODA SDK is one source, so every SDK spelling takes a `DESCRIPTIVE_NAMES.tsv` line with basis
  `one-source:gamecoda-sdk` unless a PDB set also has it (then no line). One address keeps one name everywhere (self, bindings, callers).
- **Header set (add-only):** `engine/CSalSw*.h`, `engine/CCodaBufferQueue.h`, `engine/CCodaSource.h`, `engine/CodaBufferDesc.h`,
  `engine/CodaSourceTypes.h`. A new shared header for a class that has none is allowed (SDK layout, say so). A rename or a change to
  virtual-ness inside a shared header goes to RULINGS_NEEDED.tsv first. Script headers (NScript / CQ_* / CV_*) are not yours.
- **TABLE_CHANGES.tsv:** one line per (symbol, target); a duplicate pair makes apply_table refuse the whole table.
- **Landing marker:** every gated call waits while `$S/LANDING_IN_PROGRESS` exists.
- **No git** (not even read-only). Write only under `$A`. Kill only PIDs you started. Never repeat a failing call more than twice with the
  same arguments.

## Scope, in order (one run each; hand each back as soon as it passes its gates)
1. **`buf`: the stand-in respell wave.** The landed stand-ins (census `_syms.txt`): `CAudioRingBuffer` → `CSalSwBuffer`, `CircularQueue` →
   `CCodaBufferQueue`, the `g_mixRing` / `g_monoRing` / `g_CStatic_00c5d0a0_*` globals → the SDK's `m_ProcessBuffer` / `m_FormatBuffer`
   members or statics (spell them exactly as the SDK declares them), and the `CSoftwareVoice::Resample` / `CAudioObject` users. Port each
   landed defining row and each user row (census D: / U:) so its object emits the SDK symbol; respell selves, bindings and catalog labels.
   Settle which class each stand-in really is from the SDK relocations, not from the stand-in name. List every reloc_bindings line you delete
   or respell. If a user row would break and cannot be re-ported, hold the whole wave rather than leave one address with two names.
2. **`voice`: the three voice rows** 0x00C5AF50 / 0x00C5B300 / 0x00C5B480 (AGENT_HELD.tsv), respelt to the NFB1 spellings onto
   `engine/CSalSwBaseVoice.h` once run 1's callee selves are in your overlay. Then **H-NFB1-1** (StereoFilter's inline body under
   FABLE_RETAIL_SAL_SW_BASE_VOICE_UPDATE_INLINES_PASS30 → a declaration, by a new add-only opt-in; 0x00C5AFC0 owns the body) and
   **D-NFB1-1** (0x00C6B9A0 `??0CStateVariableFilter@@QAE@XZ` → `??0CSalSwFilter@@QAE@XZ`, which means porting 0x00C5B1A0's local model
   onto the shared header).
3. Say in the report which of B's 0x00C5B7C0 RELOC_NAME warnings remain after your runs (NFB1 cleared 3 of 7).

## Hand-back (per run `$A/runs/<run>/`, as BRIEF_DEF59)
- land_scripted form: RESULTS.tsv, SELF_SYMBOLS.tsv, TABLE_CHANGES.tsv, relabel.tsv, rows/, tests/, orig/, head/, HEADERS/ (if any),
  EXPECTED_MOVES.tsv, evidence/, README.md (which B row it frees).
- Root files: NOTES.md (with the count), RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv,
  HELD.tsv, FLAGS.tsv, DEBT.tsv, runs/EXPECTED_MOVES_ALL.tsv (columns `address old new run`, with a header line), the landing order.
- For every header you change, the ppid includer proof (no default-preprocessing change).
- End with a short report: per run, rows respelt / held, which of B's warnings it clears, header opt-ins (with macros), rulings needed.
