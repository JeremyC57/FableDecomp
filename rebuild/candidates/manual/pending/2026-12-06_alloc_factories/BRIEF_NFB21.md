# Agent NFB21 (2026-12-09): the libpk sound-owner unit (F-NFB17-2, R-NFB20-2 (b)), then the rest of the SalSw wave (`PRIORITY nfb6`, resume after NFB20)

Queue lines `PRIORITY nfb20` (its F-NFB17-2 part) and `PRIORITY nfb6` in `rebuild/candidates/manual/naming/NAME_FIXES_QUEUE.tsv`. Everything in scope is A's landed
rows, their selves, catalog labels and reloc_bindings lines.

**Never touch an address that is in `rebuild/candidates/manual/UNMATCHED_ROWS.tsv`** (B's rows), and never edit B's landed rows
(`batches/*_landing_acctB_*`). B's 0x00C5B7C0, 0x00C724F0, 0x00C71E10 / 0x00C71E90 are users only: regrade them read-only, never port.
If a fix needs a B row, write it in RULINGS_NEEDED.tsv and move on. Account B is stopped (owner: no relaunch).

## Environment
```
export S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentNFB21; W=$S/w23/wt_BEH69; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; cd $W
```
- `$W` (FABLE_ROOT) is at 5318520e78, which has every landing so far, NFB20's nfb20 and e4c0 included. It is yours alone but strictly
  read-only:
  - never write, build or run any git command inside it (not even a read-only query);
  - export `PYTHONDONTWRITEBYTECODE=1`, and put every work directory under `$A`;
  - its manifest carries uncommitted lines for unlanded tier-1b rows: leave them.
- The main checkout `/home/user/FableDecomp` is also read-only for you, and no git there either.
  - If a later run must stack on a run of yours that has landed, ask main to move `$W` forward (SendMessage) rather than regenerating anything
    in the main checkout.
- **Agent DEF63 runs at the same time** in `$S/w23/wt_T1B2` / `$S/w23/agentDEF63`: do not touch either. Its addresses are the beh71 rest
  (the nB1 script Alloc families, CModeHoverBase rows, 0x00743DB0, 0x008E3720, beh66..60) and nfb21 (long-key find binders, CCrimeSet). If your closure reaches one of
  those, stop that run and send main a message.
- **Wine pipe trap:** if `pgrep -x wineserver32` finds nothing, run `wine cmd /c exit </dev/null >/dev/null 2>&1` once before grading.
- **Landing marker:** every gated call waits while `$S/LANDING_IN_PROGRESS` exists. If it stays more than about 30 minutes with no
  land_check / run_template / cl process running, stop and hand back; never remove it yourself.
- **Disk:** about 2.3 GB free machine-wide, with two agents running. Keep `$A` small; delete object trees once a step is recorded. No new worktree.

## Read
1. `pending/2026-12-09_nfb17_held/` (README with rulings R-NFB20-1 and R-NFB20-2, AGENT_FLAGS.tsv), the records
   `batches/2026-12-09_landing_nfb17_sndsys`, `batches/2026-12-09_landing_nfb20_{nfb20,e4c0}`, and NFB20's filed work
   `pending/2026-12-08_nfb2_salsw_wave/nfb20/` (AGENT_NOTES.md, stage/README.md = your wave resume point, stage/SNDOWN_PLAN.txt = the unit plan,
   AGENT_FLAGS / DEBT / HEADER_REQUESTS). NFB20's tools: `$S/w23/agentNFB20/tools` (read only; copy and repoint).
2. The wave folder `pending/2026-12-08_nfb2_salsw_wave/`: README.md (every ruling, last R-NFB19-2), and `nfb19/` (AGENT_NOTES.md, evidence/), plus `nfb18/stage/README.md` for
   steps 03-06. 
3. In `pending/2026-12-06_alloc_factories/`: `BRIEF_COMMON.md`, `BRIEF_DEF59.md` (method, gates, hand-back), `BRIEF_NFB19.md`.
4. Records: `batches/2026-12-09_landing_nfb19_{setplay,rmbuf}` (rmbuf: the re-witness control catches stale table lines),
   `batches/2026-12-09_landing_nfb18_slotleaf` (Pass-pattern hold).
5. The newest lines of `docs/pipeline/GOTCHAS.md`. In particular:
   - a test's `// Pass:` string must equal its catalog PassPattern;
   - a TABLE_CHANGES `add` whose (symbol, target) pair already exists fails the lander;
   - an anonymous-namespace RESULTS spelling stops at `?A0x`;
   - run_template never installs HEADERS/;
   - for a libpk header, ppid takes `libpk/X.h`.

## Rules
- Everything in BRIEF_DEF59's "Rules you inherit":
  - byte purity;
  - add-only opt-ins in shared headers, with a ppid proof per header;
  - strict headers and strict leaf;
  - exact PDB spellings (a one-PDB name is used as proven and noted);
  - SDK (GameCODA) and slot-position names are best-evidence names and take a DESCRIPTIVE_NAMES line with their basis;
  - one address, one name everywhere: self, bindings, callers, catalog.
- The wave rulings are decided; apply them, do not reopen them: R-NFB2-1..3, R-NFB4-1..4, R-NFB18-1, R-NFB19-1, R-NFB19-2, R-NFB20-1, R-NFB20-2.
  - R-NFB4-2: a unit lands alone only on a cut closed under one name.
  - R-NFB19-2: the pick-any CCodaObjectBase COMDATs are T3 symeq debt; there is one self, with binders.
- **Headers (add-only):**
  - libpk/CSoundEventManager.h, CSoundEventSet.h, CFader.h, CAudioResources.h are yours for the sndown unit (R-NFB20-2 (b)); libpk/CSoundSystem.h is NOT
    (0x00C09380 is parked as `PRIORITY nfb22`).
  - The wave's header set is as in BRIEF_NFB19.
  - A rename, a reorder of virtual declarations or a change in virtual-ness goes to RULINGS_NEEDED.tsv first, unless it is an add-only opt-in
    whose default leaves every current includer byte-identical (ppid proof).
- **TABLE_CHANGES.tsv:**
  - one line per (symbol, target), witnessed by a row of the run;
  - out-of-run witnesses go in HAND_TABLE_CHANGES.tsv;
  - every T3_PORT_QUEUE line a run resolves goes, exact, in its T3_PULL.tsv;
  - list every stale table line the re-witness control would trip on (as F-NFB19-1).
- **Claims:** never write an address into anything main appends to COORDINATION_CLAIMS (main writes claims).
- **No git.** Write only under `$A`. Kill only PIDs you started. Never repeat a failing call more than twice with the same arguments.

## Scope, in order (stop at a gate that fails and hand back what you have)
1. **sndown** (R-NFB20-2 (b), plan `nfb20/stage/SNDOWN_PLAN.txt`):
   - 0x00C13470 / 0x00C11D00 move off their local CSoundEventManager models onto libpk/CSoundEventManager.h (new +0x7B8 layout branch,
     add-only), with the add-only declarations in CSoundEventSet.h / CFader.h / CAudioResources.h.
   - The closure NFB20 mapped (about 18 rows) comes along: the pick-any ??_G stand-ins 0x00C135B0 (CAudioResources) / 0x00C13590
     (CTimerHost), 0x00C1C230 -> ~CAudioResources, 0x00C1BED0 -> CAudioResources::SetHeadroomBits (F-NFB20-1), 0x00C10B30 again, and the
     ~CFader / ~CTimerHost bindings.
   - Settle ~CSoundEventSet QAE v UAE from the PDB sets and the retail bodies before you build (vtable or not); if the evidence is split,
     put it in RULINGS_NEEDED.tsv and do the wave first.
   - Goal: strict PASS where HEAD is HEADER_POLICY, same bytes. Sub-runs that land in order are fine when each stays one-name.
2. **The wave, from `nfb20/stage/README.md`:** the optional 0x00C3C840 `??_GCCodaObjectBase@@UAEPAXI@Z` respell (T3 nf404 / nf432 name it);
   step 03 (with the e4c0 unwind debt D-NFB20-2: the parents' member classes need ??0CSalSwBuffer at 0x00C5D0A0), then steps 04-06,
   0x00C5ACB0, the g_OpenAL family (H-NFB13-1), slot 19; finish with a read-only regrade of B's 0x00C5B7C0 / 0x00C724F0.
3. Optional, if the context allows: F-NFB20-2 (11 libpk/CSoundEventManager.h slots with made-up names where Ego_r / FableWin LHA::CEngine
   names every slot) as add-only opt-ins plus their selves.

Hand back each land-ready run as soon as it passes its gates. Keep `$A/stage/README.md` current: start it as a copy of NFB19's.

## Hand-back (per run `$A/runs/<run>/`, as BRIEF_DEF59)
- **land_scripted form:**
  - RESULTS.tsv, SELF_SYMBOLS.tsv, TABLE_CHANGES.tsv, HAND_TABLE_CHANGES.tsv, relabel.tsv;
  - rows/, tests/, orig/, head/;
  - HEADERS/, mirroring rebuild/include, with logs/ppid.txt;
  - EXPECTED_MOVES.tsv, with each `from` as the tracker reads it at `$W`;
  - T3_PULL.tsv, CATALOG_CHANGES.tsv;
  - evidence/, with symeq of every gained deleting destructor;
  - README.md, with the cut's closing proof.
- **Root files:**
  - NOTES.md, with the count and the landing order;
  - FOLD_LIST_ADDS.tsv, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv, FLAGS.tsv, DEBT.tsv;
  - runs/EXPECTED_MOVES_ALL.tsv (`address old new run`, with a header line).
- Send a short SendMessage to "main" for each run as it is ready.
- End with a short report:
  - per run, the rows respelt or held;
  - the header opt-ins, with their macros;
  - the stage state;
  - any rulings needed.
