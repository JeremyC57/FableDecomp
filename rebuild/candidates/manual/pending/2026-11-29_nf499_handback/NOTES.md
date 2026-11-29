# NF499 hand-back (2026-11-29): the split_fixable generator pilot, scale, T1 wave, VTABLE_UNIT evidence

## Ground rules followed
- Read only in the repo; no git (the tracker copy `tools/ns499.py` stubs git; trackdry489 / trkbase491 call it with NS_ROOT=work/trk).
  No header edits. Locks owner NF499; every row compiled was locked first and clang-prechecked (row, HEAD row, landed test) in an
  earlier call (`work/pre_<b>.log`). One heavy job at a time, each vland under `timeout 900`. No `rm` (clean.py only).
- HEAD moved during the run (coordinator note: c5119cfc9a closed 304 T3 lines, cf8690bbec R498 tracker rules). The tracker was rerun on
  the new tree (`work/st1/rec.json`; split_fixable 4,275, T1 1,702, T2 27) and every batch was screened against the working tree when
  it was generated; head/payload.json is the working-tree text (lint499 checks it is not stale).

## Tools (tools/)
| Tool | What |
|---|---|
| gen499.py | **the generator** (docstring: phases prep / census / gen / lock / gates / finish / track / t1gen). Extends unit_fix.py's unit rule to three routes plus alloc, with a compiled census instead of a text scan |
| prescreen499.py | the no-compile pre-screen of a stream's member_rename targets (stale, stay-off, T3, thin, shape, identity, family, two_edit, header) |
| shape499.py, subshape499.py | respell shape (access / retype / flatten / rename / other) and the split of the `shape` holds |
| pick499.py | seeded, one-per-class, shape-proportional pick |
| alloc499.py | route alloc: `X_Alloc` factory -> `static CTCBase* __fastcall X::Alloc(CThing&)`, with the identity check |
| access499.py | access_fix.py + `--gen-only` (no compile) + `--one-set` |
| flatten499.py | NF330 flatten_pilot v5 + `--id-basis pdb2` (no RTTI label: both PDB sets, one overload, the catalog label) |
| mkspec499.py | mkspec491 + change `mixed` (per position ptr2ref / ptr2cref / cv / int) |
| lint499.py | run-dir check against what lane_tools/land_scripted.py reads (no landing) |
| vt499.py | the VTABLE_UNIT experiment |
| ns499.py | naming_status.py (working tree after cf8690bbec), git stubbed |
| NF491 / NF489 / NF481 chain (copied, paths -> agentNF499, owner NF499) | sr491, pick491, rank489, hdrdecl491s, ref_scan491, census489, runpair489, strictpair485, gate489, gchain489, namegate489, gates481, newname491, finalize491, censusv491, trackdry489, trkbase491 |
| nf498/ | NF498's tools (no agentNF498 path was hard-coded in them; ns498.py is superseded by ns499.py) |

Changes to copied tools: lock owner NF491 -> NF499; the agentNF490 stay-off glob -> agentHP4; trackdry489 / trkbase491 call ns499.py
(the repo tracker runs `git rev-parse` for SUMMARY.md); finalize491's reason prefix no longer says NF491; setup489 starts an empty
symbol cache (no earlier cache was copied).

## Which tool was extended and why
unit_fix.py: it already had the unit semantics (the self and every landed caller of its old spelling move together), the RESULTS / UNITS /
TABLE_CHANGES shape land_scripted reads, and the wave rule. gen499 keeps those and adds: routes by respell shape, the NF491 gate chain,
a compiled census of the old spelling plus its table witnesses (GOTCHAS: the table misses callers), TABLE_CHANGES from the live table
(replace / delete when the PDB line already exists for that witness, binder lines too), a per-gate table, and the lint. retype_landed.py
was not extended: it ports local structs onto engine headers (another edit), and it writes rebuild/backlog/retype_log.tsv in the repo.

## Results (details: PILOT.md)
| Batch | Targets | ACCEPT | Route | Gates | Table |
|---|---:|---:|---|---|---|
| batches/p1 (pilot, run 2) | 50 | 4 | alloc | all gates | none (no table line binds an old spelling) |
| batches/b2 (generator-ready) | 50 | 27 | alloc | all gates; 3 gate-clean flatten rows HOLD (R499-3a) | none |
| batches/t1 (T1 access binders) | 14 ready (of 60) | 9 | access_fix --pairs edit (gen only) | all gates; link PASS (12 renames of HEAD-unresolved names), xrcheck 12/12 | 9 `replace` (binder lines) |
| batches/b3 (generator-ready, after HP4) | 50 | 32 | alloc | all gates | none |

Tracker dry run (fresh baseline after HP4): exactly the 72 ACCEPT targets move split_fixable -> agree_pdb, 0 other moves, 0 new splits.
lint499: all four run dirs OK. The hex-run grep over the folder outside work/ and input/ finds nothing.
**t1 needs no ruling. p1 / b2 / b3 (63 alloc rows) are gate-clean but rest on R499-2 (identity basis) and R499-4 (the stand-in cast).**

Hold directories: batches/<b>_hold (finalize491). Per-row, per-gate verdicts: batches/<b>/evidence/GATES.tsv. Every target's verdict and
reason (pre-screen, gen, unit, gates): batches/<b>/evidence/LEDGER.tsv (work/g_<b>/LEDGER.tsv).
Every RESULTS reason is the batch route text; no self reason carries `; target` (lint499). No test changed in p1 / b2 / t1 (tests/ empty).
T3: no accepted row is named by a T3 line (pre-screen holds every target a line names in column 2 or the unit column; t1 checks the
target and every wrong caller).

## T1-ready wave (task 4)
- T1_READY.tsv rechecked at the current tree (`work/T1_RECHECK.tsv`): 52 of 60 still ready by NF498's screen; **8 targets are named by
  a T3 line themselves** (0x0056C0F0, 0x007180B0, 0x00B230E0, 0x00A3A9C0, 0x00A3AA00, 0x0099EFB0, 0x008CBFF0, 0x00517720): held (R499-8).
- The generator fits only the **access** binders (16): gen499 `t1gen` runs access_fix's `--pairs` edit with `--gen-only`, then the same
  lock / gate / finish chain. 2 declined by the edit (no single local model of CTCHaste; a nested-scope target), 2 deferred to the next
  wave (a caller shared with another target: 0x00A6DA40, 0x0080D750 each serve two targets), 3 held by the census (another landed row
  still binds the old spelling: 0x009D1160, 0x006E1620, 0x00707AD0 / 0x00707970 / 0x007079E0), **9 ACCEPT**.
- other 18 / signature 14 / standin_alias 4 ready T1 targets: caller retypes and stand-in alias respells (gen481 / sr491 caller role).
  Not wired into gen499; listed as a different route.
- **The 2 free T2 (A2) member_rename rows** through gen499 (`batches/a2` empty): 0x005EC0F0 EnterGame Q -> U is a unit with the caller
  0x007D7FD0 and a virtual add without RTTI agreement (access route: caller edit not wired); 0x00871D50 UpdateCageRadius Q -> A is in a
  namespace scope (`NCameraModes::CStringAndCageBase`), which access_fix declines. Both hold, reasons in work/g_a2/LEDGER.tsv.

## VTABLE_UNIT (task 5)
See VTABLE_UNIT.md. Short form: HEAD constructor objects already define `??_7X` and the `??_GX` COMDAT, so the unit adds no vftable;
the Option S deleting-destructor row grades RELOCATION_MATCH at retail for 2 classes as `??_G`, and the third shows that a 30-byte `??_E`
PDB name is VC7.1's weak `??_E` alias of the `??_G` body; one object per TU gives 0 duplicates and the planted two-object control flags.

## Locks
Every NF499 lock is released at hand-back (HOLD rows by finalize491, the rest by hand). land_scripted can take the ACCEPT rows.

## Gotchas found (for GOTCHAS.md)
- sr491 writes `<out>/rows/<addr>.cpp` for EVERY role, so a `test` spec line in the same run overwrites the row with the test text (b2:
  two rows graded with `_main`; objgate NOT_EQ and the batch link saw two `_main`s). Run test lines in their own sr491 pass.
- The batch /FORCE link is one verdict for the whole batch: one bad row holds every row in finalize491. gen499 finish trims rows.txt to the
  rows that pass every per-row gate and asks for `relink491.sh` before finalizing.
- The repo tracker (naming_status.py) runs `git rev-parse` for SUMMARY.md even without --history; trackdry489 / trkbase491 must call a
  git-free copy (ns499.py, NS_ROOT=work/trk).
- A lane tool run with the default FABLE_ROOT unset wrote `D:\Documents\FableTLC/rebuild/build/landverify` into the agent folder (cleaned):
  set FABLE_ROOT (and LANDVERIFY_WORK) for every tool that imports verify_and_land.
- The new-spelling census of a member that a shared header declares is TOO_MANY by construction (R487-2 waiver: every source naming the
  identifier is a candidate; `Alloc` -> 4,772 sources). 10 alloc rows held on it.
- access_fix's `--pairs` with two pairs on one caller writes the caller twice from HEAD (the last pair wins): defer the second target.
