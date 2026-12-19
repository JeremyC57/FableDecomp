# pipeline5: symbol-map decisions to gated naming kits

One driver from naming decisions to gated kits:

decisions -> triage -> per-row pre-proof -> kit packing -> gate -> report

Nothing here commits or pushes. Every kit is proven by the repo's `naming_batch/respell_batch.py` and gated by the shared
`coordinator/kit/land_check.sh`. This is the repo copy of the Claude lane's tools. It adds a producer switch (`--lane P1|P2|P3|CODEX`, PLAN6) and
settings in place of scratch paths.

## Files
| File | What it is |
|---|---|
| `pipeline.py` | The driver. Stages are `init`, `triage`, `prove_r`, `prove`, `pack`, `gate`, `rebuild`, `report` and `all`. |
| `p5cfg.py` / `p5env.sh` | The settings (below) and the reset guard. `python3 p5cfg.py show` prints what they resolve to. |
| `pl_kit.sh` | Builds one kit: edits on a reset worktree, then `respell_batch.py prep` and `build --headers --hand`. |
| `pl_finish.py` | Writes the kit's README.md (with `## Landing`) and DECISIONS.tsv, then runs the reservation check. |
| `pl_regrade.py` | Gate step 4 (recheck + strict vland regrade) on the worktree as it stands: per ported row in `prove` and `prove_r`, per built kit in `pack` / `rebuild`. |
| `pl_redit.py` | Route R edits: renames the differing name tokens of a self row in its own source and test (plan5 `apply_tokens.py`) and sets `// Leaf:`. Used by `prove_r` and by `pl_kit.sh` for an `R.tsv`. |
| `map_to_decisions.py` | Turns symbol-map output into PLAN.tsv. It needs the map itself, which is PDB-derived and stays out of the repo, so Codex cannot run it; MAP_LEADS is its output. |
| `autoport/autoport.py` | The header port of one landed row (route A), with an override proof for virtual declarations. |
| `autoport/reserved.py` | The reservation check, per producer (PLAN6 TOOL-2: reads `plan6/queue/<producer>.tsv`). |
| `autoport/gdtor_survey.py`, `gd_edit.py`, `vt_slot.py` | The `??_G` thin-row recipe (route G, closed by default). |
| `autoport/gd_gate.sh` | Places a kit under `$FABLE_PENDING/<KIT>` and runs its `land_check.sh`. |
| `autoport/selftest.sh` | The safety rules. `--reserved-only` needs no compiler. |
| `hport/hport.py` | Unattended header ports for a list of open records: `plan` (decision or refusal per address), `run` (the stages above per producer), `report` (ported / refused / not ported). |
| `hport/brebind.py` | The binder declaration port: a binder row's stand-in callee becomes the PDB member declaration (libclang finds the calls by decorated name; objeq_rename proves the object). Used by `prove_r` and `pl_kit.sh` (`B.tsv`). |
| `hport/selftest.sh` | The binder port's safety rules and the refusal list. Needs libclang, no compiler. |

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
- **prove_r** (route R, compiles) runs one throwaway batch on a reset worktree: `respell_batch.py prep`, `pl_redit.py` (token
  renames in the row's own source and test), `respell_batch.py build --headers`, then gate step 4 on the rows it proved. Results:
  a token row proven (objeq_rename + regrade) is packed; a token row the header policy refuses (`SHARED_HEADER_AVAILABLE`) and whose
  name is not `??_*` goes to route A (autoport); `??_G` class respells the policy refuses, and rows whose tracker move respell_batch
  did not predict (`tracker_move_not_predicted`), are handed back. Binder decisions get no mechanical edit: they are handed back as
  `binder_needs_declaration_port: <class>` (`signature_differs`, `class_differs`, `member_name_differs`, `free_function_standin`,
  `special_member_or_template_standin`, `access_or_virtual_letter_only`), to be done as declaration ports in class-unit kits.
  Run `prove_r` before `prove` (it may hand rows to route A).
- **prove** (route A, and G if enabled) runs autoport on each row of a reset worktree. The leaf must equal HEAD's under the new name,
  virtual declarations need an override proof, and sizeof must not change. Gate step 4 (`pl_regrade.py`) then runs on the ported
  row (the `// Leaf:` line is set, or added, first). Nothing is kept, and the tree is restored after each row. The stage is resumable: run it under nohup or in the background.
  It takes about 6 to 20 s a row on one core.
- **pack** `[--min 20 --max 40 --tail 5 --tag NAME] [--mix]` (compiles: it builds every kit it plans) groups proven rows (union-find) by
  unit, by class and by every shared header an opt-in edits, and splits a group only if it alone exceeds `--max`. Three families are
  packed apart: `??_G` token respells, other token respells and autoport rows (`--mix` puts the non-`??_G` token respells with the
  autoport rows); a family change closes the kit. Each kit is built with `pl_kit.sh`, then gate step 4 runs on the built kit: every
  row that is not MATCH / RELOCATION_MATCH + PASS leaves at once and the kit is built again (at most 2 times); a kit that is still
  not clean, or has a file over 400 KB, is `build_refused`. A row that respell_batch reverts leaves the kit for HANDBACK. A row with an unpredicted
  tracker move is dropped and the kit is built again once. `pl_finish.py` writes README.md and DECISIONS.tsv and runs
  `reserved.py --kit`; a hit refuses the kit. README.md carries, per header opt-in, its proof (sizeof with / without the opt-in;
  for a virtual declaration the base it overrides, the retail vftable slot and the base's declaration as VC7.1 resolves it, from
  autoport's JSON saved whole in `logs/autoport/<address>.json`). A pdb-basis respell whose address has a
  `rebuild/oracles/descriptive_names.tsv` line gets a `DESCRIPTIVE.tsv` `delete` line (gate step 3c needs it). `decisions_check.py --pending` runs on the kit's DECISIONS.tsv; a FAIL refuses it.
- **gate** `[--kit NAME]` runs `land_check.sh` on the current tip. If the tip has moved, the kit is rebuilt and gated again (not
  counted; at most 4 times). On a stop, every row of the kit the last log lines (or the step 4 vland logs) name is dropped at once,
  and the kit is rebuilt and gated again: at most 2 re-gates. On a pass the README's
  GATE_LINE is filled in and the gate log is copied to `logs/`.
- **report** writes `REPORT.md` and `HANDBACK.tsv`, grouped by reason. A route R row that `prove_r` has not run yet appears as `route_r_not_proven_yet`.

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
python3 $P/pipeline.py $R prove_r                   # compiles; route R (token / binders) in one batch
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
  - `binder_needs_declaration_port: ...` (binders): a declaration port in the binder rows, in a class-unit kit.
  - `header_policy: ...` (a `??_G` class respell with a shared header): a header port by hand, or hand the row back.
  - `touches_several_rows`, `no_shared_header`, `template`: a port on your own header in the same build round, or a `T3_ADD.tsv`
    line.
  - `claimed: ...`: decisions only (`CXD_`), never staged.

## Header ports unattended (`hport/`)
```bash
export FABLE_PYLIB=<dir holding the python `clang` package>   # libclang 18; FABLE_LIBCLANG = the .so if not /usr/lib/llvm-18
python3 $P/hport/hport.py plan OUT ADDRS.tsv --map <symbol map out dir>   # OUT/<P1|P2|P3>/PLAN.tsv, OUT/REFUSED.tsv
python3 $P/hport/hport.py run  OUT [--min 6] [--max 12] [--only P2] [--until pack]
python3 $P/hport/hport.py report OUT                                      # OUT/RESULT.tsv
bash $P/hport/selftest.sh                                                 # HPORT_SELFTEST_PASS
```
`plan` takes each address's name from the symbol map's proven tier (P3 / P2 / P1 / LIB), else the tracker's `pdb_spelling`, and
runs `decisions_check.py` on it. It makes no name up. An address with no such name, a datum, a held line or an unproven template
instance is a refusal with one reason of the fixed list in `hport.py`'s docstring. Everything else is attempted, and what does
not reach a passing gate is reported `not_ported` with the tool's reason: that is hand work, not a refusal.

What `run` adds to the stages:
- **Binder records** (the self row already has its name; other rows call it through a stand-in). `prove_r` runs `brebind.py` on
  every binder row. The call becomes `reinterpret_cast<Q*>(obj)->Q::M(...)` (static and free forms: `::Q::M`), with the argument
  and return fix-ups the two signatures need. The declaration is, in this order: one the row already sees; the class's shared
  header, included under a prelude mined from landed includers, with the row's own model of that class dropped; a guarded add-only
  opt-in `FABLE_RETAIL_<CLASS>_HPORT_<ADDR>` where the header lacks the member; the row's own class only where the class has no
  shared header. A record is proven (route `B`) only when every binder row ports and the kit's tracker check shows the record move.
- **A virtual the class introduces** (EXTRA_RULES "proven virtuals"). When autoport's override proof finds no base slot,
  `prove_new_virtual` accepts the opt-in only if the row's address sits at slot N of the class's primary retail vftable, the name
  is in a PDB name set, and a probe compiled with the opt-in on reads the same slot from the `??_9` vcall thunk. The kit carries
  `VIRTUAL_PROOF.tsv`. Anything else stays refused `edit_kind_not_ruled`. The TPI introducing-slot comparison is not automated.
- Kits pack by class, and a class is never split.

Never done by the binder port: a declaration added to a row's local model of a class that has a shared header; a virtual or a
non-public member with an outside caller put into a shared header; a cast to a local stand-in struct; a rewrite of a stand-in
that has a body in the row.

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

## Declaration-edit kits (`pl_decl.sh`, owner 2026-12-18 strong local copies rules 1 and 4, coordinator ruling on the `??_G` rows)
`bash pl_decl.sh KIT DECL.tsv [HAND.patch|-] [GTHIN.tsv]`. DECL.tsv columns: copy, symbol, home, then optional basis and `home_not_self`
(why a home whose census self is not the symbol is still the right one). GTHIN.tsv columns: grow (a `??_G` row), home (the row that
constructs the class). `FABLE_DECL_PICKANY=1` turns on rule 4. Both files are validated before any build (`decl_check.py validate`:
field counts, empty fields, addresses, no scratch path). The script resets FABLE_ROOT and applies HAND.patch, then:
- `pl_decledit.py` turns each copy into the declaration. A strong out-of-class copy is deleted. With rule 4, an in-class body becomes `;`
  and an `inline` copy is deleted. It skips a copy inside a `#define`, a template, the wrong overload (parameter count) and a body
  not in the source, and writes the reason to `DECL.tsv.skipped`.
- `pl_gthin.py` removes the home model's stray `virtual ~C();` (refused when a shared header declares it) and makes the `??_G` row an
  Option S thin row of the home (the 0x004FB310 form).
- `respell_batch.py build --decl [--gthin] [--pickany]` proves each row with `naming_batch/decl_check.py`:
  - plan: the home is another row, it is not itself a planned copy of the symbol, and its census self is the symbol or `home_not_self` says why;
  - the HEAD copy is strong, or (rule 4) COMDAT selection 2 against a strong home;
  - the new object no longer defines it, and the rest of the object is equal (`rest_equal`: only the copy, the pick-any COMDATs only it used and file-static data only it read go);
  - (a) leafeq of the `// Leaf:`;
  - (b) the home's HEAD object defines the symbol, and the row + home link (no `/FORCE:MULTIPLE`; fails closed when the link did not
    run) has no LNK2005 or unresolved error on the mangled symbol and gains no LNK2005 over the HEAD row. Other clashes HEAD already had
    stay; the link is not claimed clean;
  - (c) the census reference calls the home, or the copy is comdat_cmp IDENTICAL (a rule 4 pick-any copy: IDENTICAL apart from the selection, which differs by definition; DECL.tsv says IDENTICAL_BUT_SELECTION);
  - (d) no Option S includer and no `emitter:` booking;
  - pk_all gains no NEQ.
  A `??_G` pair proves together: the home's leaf is leafeq-equal, its object is equal except the `??_G` COMDAT, that `??_G` is comdat_cmp
  IDENTICAL to the row's HEAD copy, and the thin row's `??_G` leaf is leafeq-equal.

Gate step 4 (`pl_regrade.py`) failures leave the files by column name, and the kit is rebuilt at most twice. A pl_regrade error that is
not a row's own retries without dropping rows. No rename, no reloc table line, no tracker move. A `--gthin` kit adds one
`NOHOME_BOOK.tsv` line per pair: the home's `??_G` copy, reached through the vftable, is booked `addr:<the ??_G row>` in
`nohome_copies.tsv` (the N1_E1FIX / P5C_HEAP_2 form), so gate step 5 grades it against retail (pilot: 7 BountyHunt pairs gated
`GATES_PASS`, owner link LNK2005 8 -> 0, moves 0 expected 0). A row in both files is refused by `validate`. Gate with `autoport/gd_gate.sh KIT`, and copy
`$FABLE_P5_WORK/gate/KIT.log` into the kit as `logs/gate_KIT.log` before the README names it. Pilot P1_DECL_BH_1 passed in 102 s
(step 8 `moves 0 expected 0`; step 7b owner link LNK2005 14 -> 0). Tests: `python3 naming_batch/test_decl_route.py` (the plan, parser
and editor tests need no compiler; the object and link tests need the compiler env and skip without it).

## Home change kits, owner rule 3 in-place form (`pl_decl.sh KIT DECL.tsv - - HTHIN.tsv`)
HTHIN.tsv columns home, parent, copy, symbol, edit (inline / decl / none) [, new_leaf]. `pl_hthin.py` marks each copy's own out-of-class
definition `inline` (decl: deletes it; none: the copy is already an in-class / inline body and stays unchanged) and makes the home an Option S
thin row of the parent copy row (the 0x004FB310 form; new_leaf respells the home's `// Leaf:`, a W1 home that took an older spelling).
The owner described the header-body form; this is the in-place equivalent the 20-home pilot tested. `respell_batch.py build --hthin` proves
each home with its copy rows, all or none: each changed copy row leafeq-equal, rest of object equal except the symbol (strong -> pick-any or
gone), no Option S includer or emitter booking, pk_all gains no NEQ; the parent emits the symbol pick-any, comdat_cmp IDENTICAL to the HEAD
home's copy apart from the selection; the thin home (compiled at its own path, own flags) leafeq-equal under old -> new, still defines every
other strong external of the HEAD home, inherits no strong definition from the parent TU (gate step 6b reads a parent's debt as new in the
home), no landed row includes it; pk_all gained NEQ only as the parent's HEAD debt (then PK_DEBT.tsv + T3_ADD.tsv lines; gate step 6b
still refuses a debt copy whose home is strong); the copy rows link without /FORCE:MULTIPLE with no LNK2005 on the symbol. A new_leaf home
is a self respell (SELF_SYMBOLS / RENAME / LEAFEQ). Gate step 6 compares a thin home's vtgate2 verdict with the home's own HEAD verdict, so
a parent whose vftable verdict is not GATE2 OK blocks its homes (pilot 2026-12-18: P1_HTHIN_1 3 homes, P1_HTHIN_2 3 homes incl. 2 W1).

## Limits
- **Route R** proves token respells only. Measured 2026-12-18 on all 200 lane A token / binder decisions: binders 139, 0 proven
  (each needs a declaration port); tokens 61, 1 proven by rename, 45 refused by the header policy (incl. all 37 `??_G` class
  respells), 13 re-routed to autoport (5 ported). `pl_redit.py` and `prove_r` have no selftest case.
- **Route A, constructors and destructors.** autoport parses an initializer list (kept verbatim) and a destructor name, and drops a
  row-local template the header chain already supplies (C2953), but on 66 constructor / destructor rows it ported none (52 compile
  errors of the local class model against the shared headers, 12 leaf differences). Its sibling map pairs `?name@` callees only,
  not `??0` / `??1`.
- **Route G** (`??_G` thin rows) is closed by default (`--gdtor` reopens it). It found almost no supply outside the CCombatAction
  classes, and its README text assumes lane A.
- **Behaviour tests.** autoport's pre-proof does not build the row's behaviour test. `prove` runs gate step 4 on each ported row,
  and `pack` runs it again on the built kit, so rows that break only together are dropped before the gate.
- **Gate stops.** The drop rule reads the last 25 log lines (and the step 4 vland logs). A stop that names no row leaves the kit
  `gate_stopped`.
- **Concurrency.** One run at a time per `FABLE_ROOT`: every reset stage resets the whole tree.
