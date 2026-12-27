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
  - `FABLE_EXE` is exported by default (the retail exe under `$S/dl`): pk_all `--addrs`, gates and the oracle of rows not in the catalog (`tools/gp.py`) need it. Grep evidence/ for `Traceback` before a hand-back.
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
| `fx/grade.sh <run> head\|new` | Grades plain and strict (STRICT_HEADERS + STRICT_LEAF) with `--recheck-landed`. The new mode grades in a shadow root with the rows and `tests/` overlaid, and `runs/<run>/include/<rel>` overlaid on `rebuild/include/<rel>` (a header edit). A row's own `// Flags:` line (base /O2 /Oy /W3 dropped) replaces the catalog flags in the new payload; ship the matching `CompilerFlags` CATALOG_CHANGES lines. |
| `fx/results.py <run>` | Writes RESULTS.tsv (`address verdict old new reason`, ACCEPT / HOLD) and RESULTS.c32w.tsv (verdict OK / CHECK / WORSE, the leaves, the four grades, the test). A truncated C++ new leaf (starts `?`, no closing `Z`) that prefixes HEAD's self_symbols symbol is written as that symbol. |
| `fx/pk.sh <run>` | Runs pk_all on the new and HEAD objects (land_check's command line) → evidence/PKLAND_new\|head_<addr>.tsv. |
| `fx/rungates.sh <run...>` | Runs `tools/gates.py` on the new strict objects and the tracker dry run with the run's own TABLE / CATALOG / DESCRIPTIVE / SELF changes → evidence/GATES.tsv, TRACKER_SIM.tsv. |
| `fx/gained.py <new pk> [<head pk>]` | The gained-copy test (R524-1 / NF532-4). Each HOLD needs a sha1 waiver (`work/comdat.py`) or a DEBT line. |
| `fx/inplace.py <run...>` | Writes SELF_SYMBOLS.tsv (respelt leaves) and relabel.tsv (catalog module / name vs the new leaf). A truncated C++ `// Leaf:` prefix (starts `?`, no closing `Z`) that prefixes HEAD's self_symbols symbol counts as unchanged; one with no such line stops the tool. | An EH funclet row (new leaf `Unwind@<addr>`) gets its parent's new leaf as symbol (the parent = the run row whose source it `#include`s), leaf_given kept; a parent outside the run stops the tool.
| `fx/full.sh <run...>` | Runs the whole chain: grade head, grade new, results, pk, gates + sim, gained, inplace. |
| `fx/simargs.py <tag> <run...>` | Prints the `export` lines of the `trksim2.sh` options for a group of runs (RESPELL, SSFIX, TABCHG, DESC / DESCDROP, OVL catalog). |
| `fx/groupsim.sh <tag> <out> <run...>` | One tracker dry run for in-place and new-row runs that land together: the group's own increment. | A new-row run's SELF_SYMBOLS symbol replaces its payload leaf as the self (an `Unwind@` row's self is the parent's function).
| `fx/cc.sh <src> <obj> [flags]` (`fx/cc.py`) | Compiles one TU exactly as the grader does (flags, row defines, include path), with a timeout. |

## New rows (Codex rows not in the catalog): `tools/`
| Tool | What it does |
|---|---|
| `tools/gp.py <outdir> <addr...>` | Builds payload + oracle + rows_info from `$X/rows/<addr>/`. A port in `$A/ovr/<addr>_test.cpp` wins over Codex's test, and `$A/ovr/<addr>.cpp` (a C32X edit of the source) over Codex's source. Reads Codex text only, never runs it. |
| `tools/gen_payload.py <outdir> <addr>=<src>[,<test>]...` | The generic payload builder behind gp.py: module / name from ROWS.tsv or the catalog, leaf and flags from the source's `// Leaf:` / `// Flags:` lines, oracle from the catalog or FABLE_EXE. | An `Unwind@` row whose source says `funclet block offset N` gets `funclet_offset` N (as recheck.py), so it grades as a slice of the parent's `$L` block.
| `tools/mkrun.sh <run> <addr...>` | Builds the full evidence in work/run_<run>: strict and plain grades, gates, link check, vtgate2, pk_all, objcheck9, tracker moves. `C32X_OVL="rel=src ..."` grades in a shadow ($K/sbx) with those files overlaid (W and FABLE_ROOT point at the shadow), e.g. a header another run changes. |
| `tools/mkfiles.py <run>` | Writes the hand-back folder runs/<run> from that evidence: landing files, evidence/, a README draft, the case-insensitive T3_PORT_QUEUE grep, the 400 KB check. rows/ takes `$A/ovr/<addr>.cpp` when present and must equal the graded payload source (the tool stops otherwise). EXPECTED_MOVES has the `run` column; BOUNDS.tsv uses `start length name evidence` (new function starts only; length-only notes go in the README). |

## Shared: `tools/` and `work/`
| Tool | What it does |
|---|---|
| `tools/vgrade.py <payload> <oracle> [opts]` | verify_and_land with a timeout on every step. Never lands. |
| `tools/gates.py <workdir>` | Per-row gates (see its header for the columns) → gates.tsv, pairs/, defs/. |
| `tools/linkdup.sh <workdir> [addr...]` | Compiles the landed definers from HEAD, then runs deflink on each row object plus its definers. Prints `definers / no_object / own_dups`. |
| `tools/deflink.py [-s SYM] obj...` | COMDAT-aware duplicate-definition check (what LNK2005 would reject). |
| `tools/coff.py` | Minimal COFF symbol / section reader (selection, size, sha1) shared by the above. |
| `tools/trksim2.sh <workdir\|-> <out> [addr...]` | Tracker dry run (naming_status --dump-rec) in a shadow of the worktree against `$A/trk/rec.json`. Options RESPELL / TABCHG / TABDROP / SSFIX / DESC / DESCDROP / OVL / TAG. TABCHG mimics apply_table: delete / replace / rewitness act on every line of a (symbol, target) pair; a replace with an empty witness keeps each line's witness. |
| `tools/headrec.sh [out]` | Rebuilds `$A/trk/rec.json` from the worktree. Run it after every worktree refresh. |
| `tools/mkshadow.py <dst> <root> rel=file...` | Symlink shadow of the repo with file overlays. |
| `tools/qname.py <mangled>...` | Module and name of a mangled symbol (llvm-undname). |
| `work/comdat.py <sym> <obj>...` | Selection, size and sha1 of the section that defines `sym` (the evidence for byte-identical copies). |
| `work/tabdiff.py <run>` | Table lines a respelt row no longer references (GONE), and its new externals with their pair targets (NEW): the raw material for TABLE_CHANGES. |
| `tools/buildstatus.py [--state D] [--out D]` | Rebuilds `$A/STATUS.tsv`, `HELD.tsv` and `UNITS.tsv` for the open Codex pass 32 rows from RESERVED.tsv (open = not "landed"), X STATUS / verify/ROWS_C32 / c32v+c32w AGENT_HELD (the last recorded gate, not recomputed), row and test presence, the T3 grep, a grep of the c32x batch records (`c32x_refs`) and `c32x/state/` (NOTES_MEMORY.tsv slice notes, UNITS_KNOWN.tsv). Rerun after every landing. |
| `work/tt.py <addr> <obj> <test> <workdir>` | Compiles, links and runs one test against a row object (the grader's own behaviour_of). On TCC_FAIL / LINK_FAIL it reruns that step and prints the compiler or linker output. |
| `work/objcmp.py old.obj new.obj [old_sym [new_sym]]` | SAME / DIFF of one function between two objects (bytes, relocation offsets and kinds), plus `rename old -> new` lines for relocations whose target spelling changed. The no-oracle proof of an in-place respell. |
| `work/ccpair.sh <outdir> addr=old.cpp,new.cpp ...` | Compiles both sources with fx/cc.py (each file's `// Flags:` line) and runs objcmp; the old symbol comes from self_symbols.tsv, else its `// Leaf:` line. `NOCC=1` reuses the objects. Writes <outdir>/SUMMARY.txt. A truncated new `// Leaf:` that prefixes HEAD's self_symbols symbol resolves to it. |
| `work/objfull.py <old.obj> <new.obj>` | Whole-object compare for a header edit that must change nothing: every section's bytes (.debug$* / .drectve skipped), every relocation (offset, type, target name), every symbol (name, section, value, class). Prints `bytes SAME|DIFF  names SAME|DIFF`, then `name old -> new` and `extra` lines. |
| `work/incwalk.py <root> <header...>` | Every file under rebuild/src, rebuild/tests and rebuild/include that reaches the header(s) through a transitive `#include "..."` chain (macros ignored: a superset), with the chain. Use it to find every landed source and test a header edit touches; then grade them in an in-place check run (fx/mkrun.sh, sources unchanged, the header in runs/<run>/include) and objfull.py head vs new. |
| `work/lnk.py <outdir> obj...` | A real VC7.1 link (`/DLL /NOENTRY /FORCE:UNRESOLVED`, `LINK=` cleared) of the objects: prints rc and every LNK2005 / LNK1169 line. The objects go in a response file; `link.log` exists only when the link ran to an end, else `link_failed.txt` and exit 1 (`test_lnk.py`). The proof a selection read (deflink) only predicts (GOTCHAS nf80 / nf88). |
| `work/movesplit.py <group_sim> <base_sim> <newrun> <inplace_run>...` | Splits a group tracker sim into per-run EXPECTED_MOVES.tsv (`address old new run`, real moves only). A move goes to the new-row run when the in-place sim alone does not produce it, else to the in-place run that owns the address (rows.txt), else to the run whose own TRACKER_SIM lists it. The files together equal the group sim's moves. |
| `work/tabsim.py <reloc_bindings.tsv> <TABLE_CHANGES.tsv>...` | Applies the files in landing order with apply_table's exact rules, in memory: an add of an existing pair, or a delete / replace of a missing one, is a miss, and a file with any miss would write nothing. Run it on every group before hand-back. |
| `work/postpk.py <outdir> <landed_run,...> <check_run,...>` | land_check post's pk stage replayed before landing: a worktree shadow whose reloc_bindings / self_symbols / auto-re-candidates carry the landed runs, pk_all --leaf on every new object, then R524-1 / NF532-4 / RN564-2 / reach-only against HEAD's pk output. Writes POSTPK.txt; exit 1 on a failing row. Run it on every group before hand-back. | Run it under the lane env (`source env.sh; c32_lane`): pk_all's object reader needs the lane objdump, and FABLE_EXE must be exported. An `Unwind@<addr>` row's leaf is taken from its SELF_SYMBOLS symbol (the parent function, whose TU it includes). A new row with no `// Leaf:` line (an EH funclet) is checked as `Unwind@<addr>`, then the SELF_SYMBOLS symbol.

## Typical flows
- **In-place:**
  1. `fx/mkrun.sh k1 <addrs>`, then edit `runs/k1/rows/*.cpp` (and `tests/`).
  2. `fx/full.sh k1`.
  3. `work/tabdiff.py k1` → TABLE_CHANGES.tsv; add CATALOG_CHANGES / DESCRIPTIVE_CHANGES.
  4. `fx/rungates.sh k1`.
- **New rows:** `tools/mkrun.sh k1n <addrs>`, then `tools/mkfiles.py k1n`.
- **A group landing together:** `fx/groupsim.sh s1 out.tsv k1 k2 k1n`. A new-row run's own increment = that sim minus the sim of the
  in-place runs alone (`fx/groupsim.sh s1base out2.tsv k1 k2`). Then the gained check and waivers. The link check of new-row
  objects against the in-place runs' new objects: `tools/deflink.py`.

## Hand-back file formats
- **TABLE_CHANGES.tsv:** `action symbol target witness note`. Actions are `add` / `delete` / `replace` (symbol `OLD -> NEW`) /
  `rewitness`.
- **CATALOG_CHANGES.tsv:** `address field new old note`. Field is `auto_re_name`, `pass_pattern` or `flags`.
- **DESCRIPTIVE_CHANGES.tsv:** `action address symbol basis note`. Actions are `delete` / `add`.
- **SELF_SYMBOLS.tsv:**
  - In-place runs: self_symbols.tsv format too (`address symbol status leaf_given`); land_scripted writes the real lines itself.
  - New-row runs: `address symbol status leaf_given`.
- **DEBT.tsv:** `address debt evidence`. One R-HOSTMODEL line per model-only test.

## State (commit with the tools)
- `state/NOTES_MEMORY.tsv`: `address slice note`, the C32X findings that live nowhere else (slice membership, respell evidence, holds).
- `state/UNITS_KNOWN.tsv`: `unit kind open_rows landed_rows_touched state`; `@<slice>` in open_rows expands to that slice's rows.
- Codex rows: `c32env.codex_row(a)` resolves `$X/rows/<a>/` or `$X/t1b/<a>/`; for the 7 addresses in both, `verify/ROWS_C32.tsv` `source` decides (the file the coordinator graded); the test falls back to the other dir.

## Not rewritten (lost with the old scratchpad)
- `fx/mkrun_sbx.sh` (sandboxed in-place skeleton), `tools/own.py` (ownership of retail callers), `tools/units.py` (tracker / LNK2005 unit grouping), the `mx*` matrix tools and `MATRIX.tsv`. Units beyond S1A/S1B/S2/S3 are listed as RECOMPUTE in `UNITS.tsv` until these exist again.
