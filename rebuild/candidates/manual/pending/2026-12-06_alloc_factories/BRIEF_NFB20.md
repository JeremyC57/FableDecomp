# Agent NFB20 (2026-12-09): `PRIORITY nfb20`, then the rest of the SalSw wave (`PRIORITY nfb6`, resume after NFB19)

Queue lines `PRIORITY nfb20` and `PRIORITY nfb6` in `rebuild/candidates/manual/naming/NAME_FIXES_QUEUE.tsv`. Everything in scope is A's landed
rows, their selves, catalog labels and reloc_bindings lines.

**Never touch an address that is in `rebuild/candidates/manual/UNMATCHED_ROWS.tsv`** (B's rows), and never edit B's landed rows
(`batches/*_landing_acctB_*`). B's 0x00C5B7C0, 0x00C724F0, 0x00C71E10 / 0x00C71E90 are users only: regrade them read-only, never port.
If a fix needs a B row, write it in RULINGS_NEEDED.tsv and move on. Account B is stopped (owner: no relaunch).

## Environment
```
export S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentNFB20; W=$S/w23/wt_BEH69; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; cd $W
```
- `$W` (FABLE_ROOT) is at d8ec75b989, which has every landing so far, NFB19's five runs included. It is yours alone but strictly
  read-only:
  - never write, build or run any git command inside it (not even a read-only query);
  - export `PYTHONDONTWRITEBYTECODE=1`, and put every work directory under `$A`;
  - its manifest carries uncommitted lines for unlanded tier-1b rows: leave them.
- The main checkout `/home/user/FableDecomp` is also read-only for you, and no git there either.
  - If a later run must stack on a run of yours that has landed, ask main to move `$W` forward (SendMessage) rather than regenerating anything
    in the main checkout.
- **Agent DEF62 runs at the same time** in `$S/w23/wt_T1B2` / `$S/w23/agentDEF62`: do not touch either. Its addresses are the def62 /
  beh71 queue lines (insn: the 0x00C14080 / 0x00C14270 request-queue chains; clothenum; nb1; CModeHoverBase). If your closure reaches one of
  those, stop that run and send main a message.
- **Wine pipe trap:** if `pgrep -x wineserver32` finds nothing, run `wine cmd /c exit </dev/null >/dev/null 2>&1` once before grading.
- **Landing marker:** every gated call waits while `$S/LANDING_IN_PROGRESS` exists. If it stays more than about 30 minutes with no
  land_check / run_template / cl process running, stop and hand back; never remove it yourself.
- **Disk:** about 2.3 GB free machine-wide, with two agents running. Keep `$A` small; delete object trees once a step is recorded. No new worktree.

## Read
1. `pending/2026-12-09_nfb17_held/` (README, AGENT_FLAGS.tsv: F-NFB17-1, F-NFB17-2) and `batches/2026-12-09_landing_nfb17_sndsys`
   (the libpk/CSoundEventManager.h opt-in FABLE_RETAIL_CSOUNDEVENTMANAGER_DTOR, R-NFB17-1).
2. The wave folder `pending/2026-12-08_nfb2_salsw_wave/`: README.md (every ruling, last R-NFB19-2), and `nfb19/` (AGENT_NOTES.md,
   stage/README.md = your wave resume point, stage/HEADERS, stage/DESCRIPTIVE_NAMES_STAGED.tsv, evidence/), plus `nfb18/stage/README.md` for
   steps 03-06. Agent NFB19's tools are in `$S/w23/agentNFB19/tools` (read only): copy them into `$A/tools` and repoint them (`$W` moved).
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
- The wave rulings are decided; apply them, do not reopen them: R-NFB2-1..3, R-NFB4-1..4, R-NFB18-1, R-NFB19-1, R-NFB19-2.
  - R-NFB4-2: a unit lands alone only on a cut closed under one name.
  - R-NFB19-2: the pick-any CCodaObjectBase COMDATs are T3 symeq debt; there is one self, with binders.
- **Headers (add-only):**
  - libpk/CSoundEventManager.h is yours for nfb20 (it is libpk, but nfb20 is the class's own queue item).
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
1. **`nfb20`** (F-NFB17-1): 0x00C10B30 is slot 0 of `??_7CSoundEventManager@@6B@` (0x012B2748), declared `virtual void AddToWorld(void*)` in
   libpk/CSoundEventManager.h.
   - Its landed self `?Add@CEditControlCentre_00c10b30@@QAEXPAX@Z` is made up. Respell it to the header slot's exact spelling (check the PDB
     sets for the class and slot first) and port its binders.
2. **F-NFB17-2:**
   - Move 0x00C13470 / 0x00C11D00 off their local CSoundEventManager models onto libpk/CSoundEventManager.h (add-only opt-ins for the
     +0x7B4..+0x7C4 owned parts and the +0x7D8 fader).
   - Move 0x00C09380 off its local CSoundSystem / CAudioParamBlock (libpk/CSoundSystem.h; R-NFB11-3 applies).
   - The goal is strict PASS where HEAD is HEADER_POLICY, with the same bytes. Hand back what grades; put a layout conflict in
     RULINGS_NEEDED.tsv.
3. **The wave, from `nfb19/stage/README.md`:**
   - **run e4c0 (R-NFB19-2):** 0x00C3E4C0 -> `??1CSalSwBuffer@@UAE@XZ` plus its 7 referencers. The four unwind funclets go through their parents
     0x00C3F490 / 0x00C55130 / 0x00C555E0 / 0x00C5B1A0, which overlap step 03's ctors. Do them together, or first with minimal member-dtor ports.
   - the optional 0x00C3C840 `??_GCCodaObjectBase@@UAEPAXI@Z` respell;
   - step 03, then steps 04-06;
   - 0x00C5ACB0;
   - the g_OpenAL family (H-NFB13-1, `pending/2026-12-08_nfb13_held`);
   - slot 19.
   - Finish with a read-only regrade of B's 0x00C5B7C0 / 0x00C724F0.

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
