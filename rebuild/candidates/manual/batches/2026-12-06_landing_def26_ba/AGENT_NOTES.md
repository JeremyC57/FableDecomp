# Agent DEF26 (2026-12-06): the def lane after DEF25 (worktree wt_DEF26, HEAD c7b0be0b03)

## Status
| hand-back | rows | state |
|---|---|---|
| runs/ba | scope 1: 0x00531BA0 NUISystem::CComponent::AddPositionChild onto the shared headers, self QAE -> UAE; new add-only C2DVector.h opt-in FABLE_RETAIL_C2DVECTOR_ADD_Y_FIRST_COPY_RHS_X (granted header); 2 made-up binders deleted | **READY** (strict RM PASS; pk 1 NEQ pick-any copy identical to the landed 0x005331A0 object; land_check PASS after the claim check) |
| runs/rd | scope 3: 0x00556540 CanAcceptChanges and 0x00556520 IsRedefinerListActive ported onto NUISystem_CRedefinerList.h (selfs respelt to the Ego_r + FableWin static members), 0x013B8AC4 renamed to Ego_d's protected static `PRedefinerList` in its four other emitters (R522-7: 0x00556470 / 0x00557360 / 0x005565C0 / 0x005566A0); 3 made-up lines deleted, 1 add; relabel x3 | **READY** (strict RM PASS x3, HEAD grade x3; pk no NEQ gained; land_check PASS after the claim check) |
| held | scope 2 (the g_ListRegistry cascade), skipped out of order: on inspection it is about 7 rows (two ports incl. the full ~CList destructor over three vftables, five callee respells, two of them wrong-module stand-ins) and needs new NUISystem header declarations (GetDef slot, the def's RegisterInListRegistry, CManager::RemoveInputListener), more than this session's context; scope 3 was done first because it was one bounded unit. Scope 4 (runs 4 / 5, 0x0062A180 and the CWorld rows) not attempted | HELD.tsv |

## Landing order
ba, then rd. Independent (no shared row, header, table line or witness). EXPECTED_MOVES measured cumulatively in that order (gen/trkruns.sh:
tables with relabel / SELF_SYMBOLS / TABLE_CHANGES applied and the run sources swapped in): ba 3 moves (0x00531BA0 agree_unverified -> agree_pdb,
0x0052E580 split_fixable -> agree_pdb, 0x00535240 split_unknown -> agree_std); rd 3 moves (0x00556520 / 0x00556540 split_fixable -> agree_pdb,
0x013B8AC4 split_unknown -> agree_pdb). ba re-measured with its one derived witness line (0x00535240's own self, witness 0x00531BA0):
identical. rd has no derived line (its one new spelling is the explicit add).

## Main check
Against /home/user/FableDecomp (no git) at hand-back: every orig/ source and test of ba / rd (14 files) equals main's copy, both header
bases (C2DVector.h, NUISystem_CRedefinerList.h) equal main's, and all 5 TABLE_CHANGES delete lines are present on main's reloc_bindings.tsv
with the same witness. land_check pre (both runs) stops only at the coordinator's claim line; land_check_rest PASS.

## T3 lines ported
None (land_check_rest for both runs: no T3 line, live lock or open claim names a row).

## Headers
- engine/C2DVector.h (granted to DEF26 for 0x00531BA0, add-only; in no lane's set, not in BRIEF_BEH31's): a new `#elif` arm
  FABLE_RETAIL_C2DVECTOR_ADD_Y_FIRST_COPY_RHS_X of the operator+ chain (after ADD_COPY_RHS_X). It differs from the grant's wording: it is an
  alternative to ADD_COPY_RHS_X (dead if both are defined, the earlier arm wins) and it does copy the right-hand side (only for X, after the
  Y sum); the row needs neither a second form nor ADD_COPY_RHS_X because this one form gives both of its sums. No static assert in the header.
- engine/NUISystem_CRedefinerList.h (NUISystem headers: my set; not in BRIEF_BEH31's): FABLE_RETAIL_CREDEFINERLIST_PREDEFINERLIST
  (IsRedefinerListActive declaration + protected static PRedefinerList). Its size assert is already pinned (AT(30)).
hdrcheck2: default=same and every pre-existing macro =same for both. Landed includers preprocess identically (runs/*/evidence/PPINCLUDERS*.txt):
CRedefinerList.h 9 src + 0 tests, 0 differ; C2DVector.h 14,206 src + 1,679 tests (closure of 1,125 headers), 0 differ.

## Findings
- **VC7.1 orders the two memory operands of a C2DVector component sum canonically**, not by source text: `X+v.X` / `v.X+X` give identical
  bytes; what moves the load order is which object the operand is read through (a copy temporary, a reference alias) and the order the two
  component sums are formed. 0x00531BA0's two operator+ sums need opposite orders, and only "copy the right-hand X, sum Y first into a
  local" fixes both without ADD_COPY_RHS_X's hoisted copy (one fxch). Searched: 8 forms x 4 operand orders, then 6 x 2 and 6 x 2, plus
  about 25 single compiles (x/ba/keep/mat*.out, forms*.tsv).
- **Passing an operator+ temporary straight to a `C2DVector&` setter** is VC7.1-legal (C4239 at /W4) but fails the clang gate; the named
  local form compiles to the same bytes here, so use it.
- **0x013B8AC4 had four emitters of the made-up `s_pActiveList`** (DEF25 counted one per spelling): the binding table names only one
  witness per line, so census every landed source before deleting a data line.
- **The g_ListRegistry cascade is bigger than one find/erase pair**: ~CList 0x0053B7F0 is a full destructor whose member-destructor callees
  0x005357E0 / 0x0053CD46 are wrong-module CActiveFile::OnReadFinished stand-ins, and 0x00535F38 (__find) is the CList* instantiation
  catalogued as CComponent* (NAME_FIXES).
- gen/postrun.sh takes PKH / PKN (the head / new grade dirs) so pk and relsym can run on non-strict objects when the strict grade of an
  R522-7 row stops at HEADER_POLICY (no object).

## Process disclosures
- No git (the shim was on PATH only for trk.py's naming_status; land_check ran without it). Every grade / compile / land_check waited on
  LANDING_IN_PROGRESS. Wrote only under $A. Killed no process. Compile experiments for 0x00531BA0 ran without the clang gate only for the
  temporary-to-reference spelling (VC7.1-legal; each finished, none hung).
