# Agent NFB4 (2026-12-08): the SalSw wave as one staged unit (ruling R-NFB2-1 (a)), for account B's 0x00C5B7C0

You replace agent NFB2, which held its wave whole. Its hand-back is committed at `rebuild/candidates/manual/pending/2026-12-08_nfb2_salsw_wave/`
(README with rulings R-NFB2-1..3 and the added gates, AGENT_CLOSURE.tsv, AGENT_NAME_FIXES.tsv, AGENT_NOTES.md, runs/buf, held/bufstage,
held/voice). NFB2's workspace `$S/w23/agentNFB2/` (tools/, sdkobj/, sdkall/, x/) stays on disk: read it only, copy what you use.

**Owner (2026-12-08, via B's log, verbatim):** "any naming changes that block your work are a priority to work on immediately with a new agent
in their own workspace". This wave holds account B's matched 0x00C5B7C0. **Never touch an address that is in
`rebuild/candidates/manual/UNMATCHED_ROWS.tsv`** (0x00C5B7C0 is B's; it appears in the closure as a user only). If a fix would need a B row,
record it in RULINGS_NEEDED.tsv and move on.

## Environment
```
export S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentNFB4; W=$S/w23/wt_BEH69; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; cd $W
```
- `$W` (FABLE_ROOT) is at the commit that added this brief. Treat it as read-only: never write, build or `git` inside it; every work
  directory under `$A`.
- **Wine pipe trap:** if `pgrep -x wineserver32` finds nothing, run `wine cmd /c exit </dev/null >/dev/null 2>&1` once before grading.
- **Disk:** about 3 GB free machine-wide and two other agents run. Keep `$A` small; delete object trees once a step is recorded.

## Read
1. In this folder: `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF59.md` (port method, gates, land_scripted hand-back), `BRIEF_NFB1.md`,
   `BRIEF_NFB2.md`, `README.md`.
2. NFB2's hand-back folder (above), all of it; the NFB1 records `batches/2026-12-08_landing_nfb1_{c298,salsw_filter}`.
3. EXTRA_RULES (`tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md`): stand-in names (2026-11-05), the ICF / folded-body
   precedents in GOTCHAS.

## Rules
- Everything in BRIEF_DEF59's "Rules you inherit": byte purity, add-only opt-ins in shared headers (ppid proof per header), strict headers +
  strict leaf, exact spellings. GameCODA SDK spellings take a DESCRIPTIVE_NAMES.tsv line with basis `one-source:gamecoda-sdk` unless a PDB set
  has them. **One address, one name:** after your unit lands there must be zero alias lines and zero RELOC_NAME among the closure's rows.
- **Header set (add-only):** `engine/CSalSw*.h`, `engine/CSalBaseVoice.h` (H-NFB2-1 granted: a default-ctor declaration for 0x00C59BA0),
  `engine/CSalOpenALVoice.h`, `engine/CCodaBufferQueue.h`, `engine/CCodaSource.h`, `engine/CodaBufferDesc.h`, `engine/CodaSourceTypes.h`. Never
  rename or remove an existing opt-in macro (renamed opt-ins broke two of B's drafts today). A change to virtual-ness goes to RULINGS_NEEDED.tsv.
- **R-NFB2-2:** the forced self flips are accepted (no friend opt-in); the four static-storage rows become the SDK static definitions.
- **R-NFB2-3:** 0x00C3E4C0's final spelling is deferred; bring the owning class of each non-buffer unwind (01215208 / 01216168 / 012161f8) as
  evidence. Staged bindings of `??1CSalSwBuffer@@UAE@XZ` to it are fine meanwhile.
- **TABLE_CHANGES.tsv:** one line per (symbol, target); a duplicate pair makes apply_table refuse the whole table.
- **Landing marker:** every gated call waits while `$S/LANDING_IN_PROGRESS` exists. **No git.** Write only under `$A`. Kill only PIDs you
  started. Never repeat a failing call more than twice with the same arguments.

## Scope, in order
0. **Early unblock check (bounded, first).** Port the three voice rows 0x00C5AF50 / 0x00C5B300 / 0x00C5B480 as `CSalSwBaseVoice` members
   (NFB1's spellings) whose bodies reference only spellings landed today (the stand-in buffer / queue / global selves as they are), with no
   alias line and no RELOC_NAME. If all three grade strict RELOCATION_MATCH + test PASS that way, hand them back at once as run `voice0`
   (land_scripted form): that frees 0x00C5B7C0 without a second spelling anywhere. If it needs new row-local stand-in models, or any of the three
   fails the strict gate after two tries, stop the check and record why in NOTES.md (the coordinator then asks the owner about option (b)).
1. **Size the closure:** vtgate2 / vtmi on the voice vtables 0x012B5C60 / 0x012B5CD0 / 0x012B8AE0 / 0x012B5D70; add every vtable emitter to
   CLOSURE.tsv (copy NFB2's into `$A` and extend it).
2. **Stacked staged runs on one cumulative overlay** (nothing handed back as landable until the closure is whole), in NFB2's landing order:
   buffer definers (start from held/bufstage), queue and source definers, the forced flips with the static rows and the ctor (D-NFB1-1), the
   public users, the voice rows, H-NFB1-1. Each step records its grades under `$A/stage/<step>/`.
3. **At the end:** regrade B's 0x00C5B7C0 draft (`pending/2026-12-08_b_authoring/00c5b7c0/` in the main checkout, read only) against the cumulative
   overlay, read-only, and report its warnings.

Stop when your context runs low; the cumulative overlay and CLOSURE.tsv are the resume point for the next agent.

## Hand-back
- `voice0` (if it passes): land_scripted form under `$A/runs/voice0/` (RESULTS, SELF_SYMBOLS, TABLE_CHANGES, relabel, rows/, tests/, orig/, head/,
  HEADERS/, EXPECTED_MOVES, evidence/, README).
- The wave: `$A/runs/wave/` in the same form once the closure is whole; otherwise `$A/stage/` plus NOTES.md with exactly what is done and next.
- Root files: NOTES.md (with the count), CLOSURE.tsv, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv,
  HELD.tsv, FLAGS.tsv, DEBT.tsv, runs/EXPECTED_MOVES_ALL.tsv (`address old new run`, header line), the landing order. ppid proof per header.
- End with a short report: voice0's result, closure size, steps staged, which of B's warnings would clear, header opt-ins (macros), every
  reloc_bindings line deleted or respelt, rulings needed.
