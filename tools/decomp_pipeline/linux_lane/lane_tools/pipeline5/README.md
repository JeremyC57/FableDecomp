# pipeline5: symbol-map decisions to gated naming kits

One driver from naming decisions to gated kits:

decisions -> triage -> per-row pre-proof -> kit packing -> gate -> report

Nothing here commits or pushes. Every kit is proven by the repo's `naming_batch/respell_batch.py` and gated by the shared
`coordinator/kit/land_check.sh`. This is the repo copy of the Claude lane's tools. It adds a producer switch (`--lane P1|P2|P3|CODEX`, PLAN6) and
settings in place of scratch paths.

## Files
| File | What it is |
|---|---|
| `pipeline.py` | The driver. Stages are `init`, `triage`, `prove`, `pack`, `gate`, `rebuild`, `report` and `all`. |
| `p5cfg.py` / `p5env.sh` | The settings (below) and the reset guard. `python3 p5cfg.py show` prints what they resolve to. |
| `pl_kit.sh` | Builds one kit: edits on a reset worktree, then `respell_batch.py prep` and `build --headers --hand`. |
| `pl_finish.py` | Writes the kit's README.md (with `## Landing`) and DECISIONS.tsv, then runs the reservation check. |
| `pl_regrade.py` | Gate step 4 (recheck + strict vland regrade) on one row, used by `prove` before packing. |
| `map_to_decisions.py` | Turns symbol-map output into PLAN.tsv. It needs the map itself, which is PDB-derived and stays out of the repo, so Codex cannot run it; MAP_LEADS is its output. |
| `autoport/autoport.py` | The header port of one landed row (route A), with an override proof for virtual declarations. |
| `autoport/reserved.py` | The reservation check, per producer (PLAN6 TOOL-2: reads `plan6/queue/<producer>.tsv`). |
| `autoport/gdtor_survey.py`, `gd_edit.py`, `vt_slot.py` | The `??_G` thin-row recipe (route G, closed by default). |
| `autoport/gd_gate.sh` | Places a kit under `$FABLE_PENDING/<KIT>` and runs its `land_check.sh`. |
| `autoport/selftest.sh` | The safety rules. `--reserved-only` needs no compiler. |

## Settings (environment variables)
| Variable | Default | Meaning |
|---|---|---|
| `FABLE_LANE` (or `--lane`) | `P1` | The PLAN6 producer: `P1`, `P2`, `P3` or `CODEX` (Codex). The PLAN5 letters `A` / `C` / `B` are aliases of P1 / P2 / P3. This picks the reservation rules, the pending folder, the kit prefix and the DECISIONS.tsv lane letter (P1 A, P2 C, P3 B, CODEX). |
| `FABLE_ROOT` | the repo holding these tools | The worktree the tools read, edit and **reset**. Use a scratch worktree (see Guard). |
| `FABLE_EXE` | none | Retail `Fable.exe` (vftable reads). Needed by route A. |
| `FABLE_VC71_ENV` | none | A bash script that sets up the compiler: Wine plus `FABLE_WINE` / `FABLE_VC71` on Linux (see `lane_tools/env.sh.template`), or native `FABLE_VC71` on Windows. Sourced before every compiling stage. Leave it unset if the shell already has that setup. |
| `FABLE_P5_WORK` | `<repo>/work/pipeline5` (gitignored) | Caches (`autoport_cache/`, `gd_obj/`), `kitwork/<KIT>/BASE`, `gate/<KIT>.log`. |
| `FABLE_KITS_OUT` | `$FABLE_P5_WORK/kits` | Built kits, one folder each. |
| `FABLE_PENDING` | P1 / P2 / P3: `rebuild/candidates/manual/pending/2026-12-18_autoport`; CODEX: `.../pending/2026-12-17_codex_plan5` | Where the gate places a kit (relative to `FABLE_ROOT`). |
| `FABLE_KIT_PREFIX` | P1 / P2 / P3 `PL_` (give each producer its own `--tag`); CODEX `CX_` | Kit name = prefix + `--tag` + `_<n>`. For Codex: `--tag D9_GameCODAMath` gives `CX_D9_GameCODAMath_1`. |
| `FABLE_GATE_SLOT` | none | Optional wrapper script: `bash $FABLE_GATE_SLOT <gd_gate.sh> <KIT>`. Unset runs `gd_gate.sh` directly. |
| `FABLE_CENSUS_CACHE` | `$FABLE_P5_WORK/census_cache` | respell_batch's `--cache`. It is also exported as `CENSUS_CACHE` for land_check step 6b. |
| `FABLE_PAUSE_FILES` | none | Optional. Space-separated files whose `0x00xxxxxx` addresses are in flight elsewhere and are refused. The old hard-wired PAUSE_STATE lists are gone (TOOL-2); name a file here to keep one. |
| `FABLE_PENDING_SCAN` | `pending/2026-12-15_plan3`, `2026-12-17_codex_plan5`, `2026-12-18_autoport`, `2026-12-18_auth11`, plus `FABLE_PENDING` | Rows of committed kits there that have not landed yet are refused. `RESERVED_SKIP_KIT=<KIT>` exempts the kit being rebuilt. |
| `FABLE_REMOTE` / `FABLE_BRANCH` | `origin` / `FullDecomp` | The tip that the reset stages fetch and detach at. |
| `S` | `$FABLE_P5_WORK` | Still read by `land_check.sh`, which refuses to run without it and sources `$S/wine/env.sh` if that exists. If your `FABLE_VC71_ENV` script uses `S`, set it yourself. |

### Guard
`prove`, `pack`, `gate`, `rebuild`, `pl_kit.sh` and `gd_gate.sh` reset `FABLE_ROOT`: `git checkout -- .`, a clean of
`FABLE_PENDING`, then a detach at the fetched tip. The first time, the guard (`p5cfg.py guard`) refuses a tree in either case:
- it has any `git status` line;
- it is the main clone, unless `--scratch-ok` / `FABLE_SCRATCH_OK=1` is given.

Once a tree has passed, it carries the marker `<git dir>/pipeline5_scratch` and the tools' own leftovers are accepted. `init`,
`triage` and `report` never reset or fetch.

Recommended setup: keep the tools in your normal clone and point `FABLE_ROOT` at a separate worktree, so a reset never changes the
tools while they run:
```
git worktree add --detach ../fable_p5 origin/FullDecomp
export FABLE_ROOT=$(realpath ../fable_p5)
```

## What runs where
| Runs anywhere (Python 3, git, `llvm-undname`; no compiler) | Needs a working VC7.1 compile (Wine on Linux or native on Windows) plus the repo's shared gate |
|---|---|
| `init` (PLAN.tsv or a MAP_LEADS file) | `prove`: autoport compiles and `pl_regrade.py` (recheck, vland, the behaviour test) |
| `triage`, including the reservation check | `pack`: `pl_kit.sh`, i.e. respell_batch `prep` / `build` (objeq / leafeq, pk_all, tracker check) |
| `report` | `gate`: `gd_gate.sh` -> `coordinator/kit/land_check.sh` (steps 0 to 9, including the real VC7.1 link at step 7) |
| `reserved.py ADDR...` and `reserved.py --kit DIR` | `rebuild KIT` |
| `plan5/tools/decisions_check.py --pending` | `selftest.sh` without `--reserved-only` |
| `selftest.sh --reserved-only` | |

The compiling stages need what `verify_and_land.py` needs: `FABLE_VC71` (RTM 13.10.3077), `FABLE_VC71_VS2003` for `rtm-vs2003`
rows on Wine, and `VC71_QFE` for `qfe4035` rows. `land_check.sh` also needs the lane tools it calls (c32x link, vtgate2, pk_all).

## Stages
- **init** `RUN init FILE [--family E1,E3] [--unit U] [--shape token,signature] [--match REGEX] [--limit N]` reads either of two
  inputs:
  - a `map_to_decisions.py` PLAN.tsv;
  - a `MAP_LEADS` file (`address current_symbol proposed_symbol basis evidence shape`). Unit, family, rows_touched and
    tracker_status come from `plan5/assign/<lane>/`.

  Each row becomes one record in `RUN/STATE.json`. Re-running adds only new addresses.
- **triage** routes each decision:
  - `R`: plain respell (shape `token` or `binders`).
  - `A`: a class member with `rebuild/include/engine/<Class>.h`; autoport ports it.
  - `G`: a `??_G` thin row (only with `--gdtor`).
  - `H`: hand-back, with a reason. The reasons are: `claimed: ...` (the reservation check), `no_catalog_row`, `already_spelt`,
    `touches_several_rows` (a signature change touching more than one row), `template`, `compiler_generated_or_operator`,
    `no_shared_header`, `not_a_class_member`, and `vector_deleting_destructor`.
- **prove** (route A, and G if enabled) runs autoport on each row of a reset worktree. The leaf must equal HEAD's under the new name,
  virtual declarations need an override proof, and sizeof must not change. Gate step 4 (`pl_regrade.py`) then runs on the ported
  row. Nothing is kept, and the tree is restored after each row. The stage is resumable: run it under nohup or in the background.
  It takes about 6 to 20 s a row on one core.
- **pack** `[--min 20 --max 40 --tail 5 --tag NAME]` (compiles: it builds every kit it plans) groups proven rows by unit and splits a unit only if it alone exceeds `--max`.
  Each kit is built with `pl_kit.sh`. A row that respell_batch reverts leaves the kit for HANDBACK. A row with an unpredicted
  tracker move is dropped and the kit is built again once. `pl_finish.py` writes README.md and DECISIONS.tsv and runs
  `reserved.py --kit`; a hit refuses the kit. `decisions_check.py --pending` runs on the kit's DECISIONS.tsv; a FAIL refuses it.
- **gate** runs `land_check.sh` on the current tip. If the tip has moved, the kit is rebuilt first. If the stop names a row of the
  kit (or a step 4 regrade line does), that row is dropped, and the kit is rebuilt and gated once more. On a pass the README's
  GATE_LINE is filled in and the gate log is copied to `logs/`.
- **report** writes `REPORT.md` and `HANDBACK.tsv`, grouped by reason. Route R rows appear there as `plain_respell_route_not_wired`.

## Codex: from a MAP_LEADS file to a gated kit
```
cd <your clone, pulled>                             # the tools run from here; FABLE_ROOT is another worktree
export FABLE_LANE=CODEX FABLE_ROOT=<scratch worktree> FABLE_EXE=<Fable.exe> FABLE_VC71_ENV=<your compiler setup script>
P=tools/decomp_pipeline/linux_lane/lane_tools/pipeline5; L=rebuild/candidates/manual/naming/plan5/codex/MAP_LEADS
R=work/pipeline5/runs/cx_C10                        # one folder per run
bash $P/autoport/selftest.sh --reserved-only        # SELFTEST_PASS (no compiler)
python3 $P/pipeline.py $R init $L/singles_C10.tsv   # or a unit file, e.g. $L/class_CTCMapwho.tsv; one module a run (--unit, --match, --family):
                                                    # pack groups by unit, not by module
python3 $P/pipeline.py $R triage                    # no compiler; your own records are not `claimed:` (a SHARED_ROWS row of other lanes is)
python3 $P/pipeline.py $R report                    # look at HANDBACK.tsv now: R rows and H reasons
python3 $P/pipeline.py $R prove                     # compiles; resumable
python3 $P/pipeline.py $R pack --tag C10_<module> --min 20 --max 40
python3 $P/pipeline.py $R gate
python3 $P/pipeline.py $R report
```
Then:
- A kit with `GATES_PASS` is in `$FABLE_KITS_OUT/CX_<tag>_<n>/`, with README.md (`## Landing`, `Built at <base>`), DECISIONS.tsv
  (lane CODEX) and `logs/gate_<KIT>.log`.
- Package it as START_HERE section 7 says (zip + SHA256SUMS). Never push.
- Before packing, check `rebuild/candidates/manual/COORDINATION_CLAIMS.tsv`. Autoport adds guarded add-only opt-ins
  (`FABLE_RETAIL_<CLASS>_SELFROWS_<KIT>`) to shared headers. If a Claude claim is open on a header the kit edits, drop that unit.
- The DECISIONS basis is copied from the lead. P1 leads are "one source" (write that in the README). `sdk:vendor signature` leads
  need a `DESCRIPTIVE.tsv` line, which the pipeline does not write: add it by hand or hand the row back.
- For HANDBACK rows, follow START_HERE sections 5 and 6:
  - `plain_respell_route_not_wired` (token / binders): `apply_tokens.py` plus `respell_batch.py prep --auto` / `build` by hand, in a
    module kit.
  - `touches_several_rows`, `no_shared_header`, `template`: a port on your own header in the same build round, or a `T3_ADD.tsv`
    line.
  - `claimed: ...`: decisions only (`CXD_`), never staged.

## Reservations (PLAN6 TOOL-2, `autoport/reserved.py`)
Ownership comes from `rebuild/candidates/manual/naming/plan6/queue/<producer>.tsv` (`P1.tsv`, `P2.tsv`, `P3.tsv`, `codex.tsv`):
- addresses listed in a line's `addresses_or_count` column (the `batch:<P>:<route>:<n>` units, and the addresses in the notes of a
  `see notes` resume line) belong to that producer;
- every other unit (`class:`, `group:`, `module:`, `tail:`, `closed:`, and every line of `codex.tsv`, which has unit / route / count
  only) is mapped through the producer's PLAN5 assign folder (P1 `assign/a`, P2 `assign/c`, P3 `assign/b`, CODEX `assign/codex`). At
  d120534d97 every queue address is in its producer's assign folder, so the folder is the whole ownership map and a queue listing
  wins only if the coordinator moves an address;
- without `plan6/queue` (an older tree) the assign folders alone are used, as PLAN5 did.

For the producer in `FABLE_LANE`:
- **Allowed:** its own records; `plan5/RESERVED.tsv` lines of its own PLAN5 lane (today every line is CODEX, so Codex's own).
- **Refused:**
  - another producer's records, and `assign/parked` (`truth` is table work, not a producer, and is not read);
  - RESERVED.tsv lines of another lane (for P1 / P2 / P3: all of them);
  - `SHARED_ROWS.tsv` rows whose `lanes` column lacks the producer's PLAN5 lane;
  - rows of committed kits in `FABLE_PENDING_SCAN` that have not landed. A kit counts as landed when a `land:` or `fix:` commit
    message names it, or when every OWNERS line matches HEAD's self symbol. To repair one of your own held kits, set
    `RESERVED_SKIP_KIT=<KIT>` (e.g. `CX_D9_GameCODAMath_1`);
  - addresses in `FABLE_PAUSE_FILES`.

Measured at d120534d97 over each producer's own records: P1 2,534 owned, 11 refused; P2 2,723, 9; P3 6,210, 52; CODEX 4,851, 29.
The refusals are SHARED_ROWS rows of other lanes, RESERVED rows, the parked kit N1_K6O, and Codex's held kit CX_D9_GameCODAMath_1.

## Limits
- **Route R** (`token`, `binders`: 56 of the 248 Codex leads) is not wired into prove / pack. `pl_kit.sh` accepts an `R.tsv` of KIT
  lines, but that path is untested.
- **Route G** (`??_G` thin rows) is closed by default (`--gdtor` reopens it). It found almost no supply outside the CCombatAction
  classes, and its README text assumes lane A.
- **Behaviour tests.** autoport's pre-proof does not build the row's behaviour test. `prove` runs gate step 4 on each ported row,
  but an includer whose test breaks only together with another row of the kit is found at the gate (one drop per gate round).
- **Gate stops.** The drop rule reads the last 25 log lines (and the step 4 vland logs). A stop that names no row leaves the kit
  `gate_stopped`.
- **Concurrency.** One run at a time per `FABLE_ROOT`: every reset stage resets the whole tree.
