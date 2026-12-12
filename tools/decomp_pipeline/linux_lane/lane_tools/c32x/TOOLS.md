# C32X lane tools

These are the tools agent C32X uses to land the Codex pass 32 rows and the in-place fixes those rows need. They were rewritten on
2026-12-12 after the container was replaced. Each tool starts with a usage header; run any of them without arguments to print it.

The coordinator commits this tree to `tools/decomp_pipeline/linux_lane/lane_tools/c32x/`. The tools find each other through their own
location, so the tree works from any place.

## Paths and environment
- **No fixed paths.** Every path comes from `$S` (the scratchpad root, required) or an override. See `env.sh` (shell) and `c32env.py`
  (Python).
- **Path variables:**
  - `A` = agent folder (`$S/w23/agentC32X`).
  - `W` = worktree, used as FABLE_ROOT (`$S/w23/wt_BEH69`).
  - `X` = Codex return (`$W/rebuild/candidates/manual/pending/2026-12-11_codex_pass32_return`).
  - `LT` = the repo's `lane_tools`.
- **Compiler and exe:**
  - `c32_lane` sources `$S/wine/env.sh`.
  - `C32X_VC71` overrides the compiler root. VC7.1 RTM 3077 is the retail compiler.
  - `FABLE_EXE` is needed only for the oracle of rows that are not in the catalog (`tools/gp.py`).
- **Timeouts:**
  - `C32X_CC_TIMEOUT`: one compile, default 150 s.
  - `C32X_STEP_TIMEOUT`: one grader step, default 180 s.
  - `C32X_GRADE_TIMEOUT`: one whole grade, default 5400 s.
- **Data folders, under `$A`:**
  - `runs/<run>/`: hand-back folders.
  - `x/rw_<run>/`: grade work for in-place runs (payloads, objects, shadow root).
  - `work/run_<run>/`: new-row evidence.
  - `work/g_<run>/`: gates workdirs.
  - `work/<run>/oracle.tsv`.
  - `ovr/<addr>_test.cpp`: C32X test ports.
  - `trk/rec.json`: the tracker baseline.

## In-place runs (landed rows re-authored at their own address): `fx/`
| Tool | What it does |
|---|---|
| `fx/mkrun.sh <run> <addr...>` | Builds the skeleton: rows.txt, orig/ (HEAD text), rows/ (the copy you edit), head/payload.json + paths.tsv (recheck.py), oracle. |
| `fx/grade.sh <run> head\|new` | Grades plain and strict (STRICT_HEADERS + STRICT_LEAF) with `--recheck-landed`. The new mode grades in a shadow root with the rows and `tests/` overlaid. |
| `fx/results.py <run>` | Writes RESULTS.tsv: verdict OK / CHECK (no match, but unchanged from HEAD) / WORSE, the leaves, the four grades, the test. |
| `fx/pk.sh <run>` | Runs pk_all on the new and HEAD objects (land_check's command line) → evidence/PKLAND_new\|head_<addr>.tsv. |
| `fx/rungates.sh <run...>` | Runs `tools/gates.py` on the new strict objects and the tracker dry run with the run's own TABLE / CATALOG / DESCRIPTIVE / SELF changes → evidence/GATES.tsv, TRACKER_SIM.tsv. |
| `fx/gained.py <new pk> [<head pk>]` | The gained-copy test (R524-1 / NF532-4). Each HOLD needs a sha1 waiver (`work/comdat.py`) or a DEBT line. |
| `fx/inplace.py <run...>` | Writes SELF_SYMBOLS.tsv (respelt leaves) and relabel.tsv (catalog module / name vs the new leaf). |
| `fx/full.sh <run...>` | Runs the whole chain: grade head, grade new, results, pk, gates + sim, gained, inplace. |
| `fx/simargs.py <tag> <run...>` | Prints the `export` lines of the `trksim2.sh` options for a group of runs (RESPELL, SSFIX, TABCHG, DESC / DESCDROP, OVL catalog). |
| `fx/groupsim.sh <tag> <out> <run...>` | One tracker dry run for in-place and new-row runs that land together: the group's own increment. |
| `fx/cc.sh <src> <obj> [flags]` (`fx/cc.py`) | Compiles one TU exactly as the grader does (flags, row defines, include path), with a timeout. |

## New rows (Codex rows not in the catalog): `tools/`
| Tool | What it does |
|---|---|
| `tools/gp.py <outdir> <addr...>` | Builds payload + oracle + rows_info from `$X/rows/<addr>/`. A port in `$A/ovr/<addr>_test.cpp` wins over Codex's test. Reads Codex text only, never runs it. |
| `tools/gen_payload.py <outdir> <addr>=<src>[,<test>]...` | The generic payload builder behind gp.py: module / name from ROWS.tsv or the catalog, leaf and flags from the source's `// Leaf:` / `// Flags:` lines, oracle from the catalog or FABLE_EXE. |
| `tools/mkrun.sh <run> <addr...>` | Builds the full evidence in work/run_<run>: strict and plain grades, gates, link check, vtgate2, pk_all, objcheck9, tracker moves. |
| `tools/mkfiles.py <run>` | Writes the hand-back folder runs/<run> from that evidence: landing files, evidence/, a README draft, the case-insensitive T3_PORT_QUEUE grep, the 400 KB check. |

## Shared: `tools/` and `work/`
| Tool | What it does |
|---|---|
| `tools/vgrade.py <payload> <oracle> [opts]` | verify_and_land with a timeout on every step. Never lands. |
| `tools/gates.py <workdir>` | Per-row gates (see its header for the columns) → gates.tsv, pairs/, defs/. |
| `tools/linkdup.sh <workdir> [addr...]` | Compiles the landed definers from HEAD, then runs deflink on each row object plus its definers. Prints `definers / no_object / own_dups`. |
| `tools/deflink.py [-s SYM] obj...` | COMDAT-aware duplicate-definition check (what LNK2005 would reject). |
| `tools/coff.py` | Minimal COFF symbol / section reader (selection, size, sha1) shared by the above. |
| `tools/trksim2.sh <workdir\|-> <out> [addr...]` | Tracker dry run (naming_status --dump-rec) in a shadow of the worktree against `$A/trk/rec.json`. Options RESPELL / TABCHG / TABDROP / SSFIX / DESC / DESCDROP / OVL / TAG. |
| `tools/headrec.sh [out]` | Rebuilds `$A/trk/rec.json` from the worktree. Run it after every worktree refresh. |
| `tools/mkshadow.py <dst> <root> rel=file...` | Symlink shadow of the repo with file overlays. |
| `tools/qname.py <mangled>...` | Module and name of a mangled symbol (llvm-undname). |
| `work/comdat.py <sym> <obj>...` | Selection, size and sha1 of the section that defines `sym` (the evidence for byte-identical copies). |
| `work/tabdiff.py <run>` | Table lines a respelt row no longer references (GONE), and its new externals with their pair targets (NEW): the raw material for TABLE_CHANGES. |
| `tools/buildstatus.py [--state D] [--out D]` | Rebuilds `$A/STATUS.tsv`, `HELD.tsv` and `UNITS.tsv` for the open Codex pass 32 rows from RESERVED.tsv (open = not "landed"), X STATUS / verify/ROWS_C32 / c32v+c32w AGENT_HELD (the last recorded gate, not recomputed), row and test presence, the T3 grep, a grep of the c32x batch records (`c32x_refs`) and `c32x/state/` (NOTES_MEMORY.tsv slice notes, UNITS_KNOWN.tsv). Rerun after every landing. |
| `work/tt.py <addr> <obj> <test> <workdir>` | Compiles, links and runs one test against a row object (the grader's own behaviour_of). |

## Typical flows
- **In-place:**
  1. `fx/mkrun.sh k1 <addrs>`, then edit `runs/k1/rows/*.cpp` (and `tests/`).
  2. `fx/full.sh k1`.
  3. `work/tabdiff.py k1` → TABLE_CHANGES.tsv; add CATALOG_CHANGES / DESCRIPTIVE_CHANGES.
  4. `fx/rungates.sh k1`.
- **New rows:** `tools/mkrun.sh k1n <addrs>`, then `tools/mkfiles.py k1n`.
- **A group landing together:** `fx/groupsim.sh s1 out.tsv k1 k2 k1n`. Then the gained check and waivers. The link check of new-row
  objects against the in-place runs' new objects: `tools/deflink.py`.

## Hand-back file formats
- **TABLE_CHANGES.tsv:** `action symbol target witness note`. Actions are `add` / `delete` / `replace` (symbol `OLD -> NEW`) /
  `rewitness`.
- **CATALOG_CHANGES.tsv:** `address field new old note`. Field is `auto_re_name`, `pass_pattern` or `flags`.
- **DESCRIPTIVE_CHANGES.tsv:** `action address symbol basis note`. Actions are `delete` / `add`.
- **SELF_SYMBOLS.tsv:**
  - In-place runs: `address old_leaf new_leaf basis`.
  - New-row runs: `address symbol status leaf_given`.
- **DEBT.tsv:** `address debt evidence`. One R-HOSTMODEL line per model-only test.

## State (commit with the tools)
- `state/NOTES_MEMORY.tsv`: `address slice note`, the C32X findings that live nowhere else (slice membership, respell evidence, holds).
- `state/UNITS_KNOWN.tsv`: `unit kind open_rows landed_rows_touched state`; `@<slice>` in open_rows expands to that slice's rows.
- Codex rows: `c32env.codex_row(a)` resolves `$X/rows/<a>/` or `$X/t1b/<a>/`; for the 7 addresses in both, `verify/ROWS_C32.tsv` `source` decides (the file the coordinator graded); the test falls back to the other dir.

## Not rewritten (lost with the old scratchpad)
- `fx/mkrun_sbx.sh` (sandboxed in-place skeleton), `tools/own.py` (ownership of retail callers), `tools/units.py` (tracker / LNK2005 unit grouping), the `mx*` matrix tools and `MATRIX.tsv`. Units beyond S1A/S1B/S2/S3 are listed as RECOMPUTE in `UNITS.tsv` until these exist again.
