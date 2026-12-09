# Agent DEF68 hand-back notes (2026-12-09)

Work dir: /tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad/w23/agentDEF68. No git used; nothing written outside this dir.
Worktree wt_T1B2: runs evdtor, mtdb, relab1, ora, maze3, sbuf were built at c569c2478e; tagger at 59bd64cf37 (moved by the coordinator).

## Runs (7), in hand-back order
| run | rows | state when I stopped | notes |
|---|---|---|---|
| evdtor | 00c2cc60 | LANDED (coordinator: cc26912024) | B's row, claim `0x00C2CC60 granted`; 1 HAND rewitness of the QAE tree-dtor line to 00c46860 |
| mtdb | 009d8630 009d85f0 | coordinator: landed in the working tree | 2 self respells; 1 delete + 1 add; 2 relabel lines; the two `??_E` slot lines left out |
| relab1 | 0091cdc0 | coordinator: applied by hand with ora (no run) | one relabel line |
| ora | 0093d720 00902392 00902db9 0090236e 008ff9a0 | coordinator: landed in the working tree | 1 self respell; header opt-in; 1 slot add; T3 nf290 set aside (RN67-1) |
| maze3 | 0090082b 0090088f 009007c7 | coordinator: landed in the working tree | thin rows on the Alloc units; no table change; NF532-4 waiver with SYMEQ |
| sbuf | 00c26240 | handed back, queued by the coordinator | 1 self respell; libpk/CStreamBuffer.h opt-in (approved); 1 delete; 1 descriptive line; test rewritten |
| tagger | 008138e0 00934100 00934120 | handed back | 1 self respell (self-line insert); 2 deletes |

Each run dir has README.md (read its top lines first), RESULTS / SELF_SYMBOLS / TABLE_CHANGES / HAND_TABLE_CHANGES / T3_PULL / EXPECTED_MOVES, evidence/.
runs/EXPECTED_MOVES_ALL.tsv has every expected tracker move.

## Not started
- Scope 3 (nfb21 rest): CCrimeSet rows 0x00639590 / 0x0065C146 / 0x0065C2D0 / 0x0065CE56 and the made-up lines at 00512da0 / 00639590 / 00638ee0.
  The coordinator has already checked the four rows against B's pools and UNMATCHED_ROWS (no hit, 2026-12-09).
- Scope 4: 0x0055FC90, 0x0070A570, 0x00519F50. 0x00698840 stays held on T3 nf300.

## Resume steps for the next agent
1. Copy this dir's tools/, shim/, shimm/ and replace `agentDEF68` with your dir name in them (they hard-code it).
2. Per run: `bash tools/mkrun.sh <run> <addr...>`; edit runs/<run>/rows/; `bash tools/grade_run2.sh <run>`; write reasons.json; `python3 tools/mkres.py <run>`
   (then fix the `old` column by hand for a self respell, and write SELF_SYMBOLS / TABLE_CHANGES / EXPECTED_MOVES); `bash tools/ppid.sh <run>` if HEADERS/
   exists; `KEEP=1 OWNCLAIM="<text of your claim line>" bash tools/allgates.sh <run>`.
3. Tell the coordinator the row list BEFORE each run (account B is running again; its pools are on main in pending/2026-12-09_b_authoring/).

## Tool notes
- allgates' vtgate2 line reads the worktree self_symbols. For a run that respells a slot target, rerun vtgate2.py with `VTG_EXTRA=<run>/SELF_SYMBOLS.tsv`
  (and `source $S/wine/env.sh` first: it needs FABLE_EXE).
- lcrest stops on a T3 line; `REL=<nf id>` simulates the coordinator setting it aside (RN67-1), which also lets postsim run. Keep the no-REL log too.
- OWNCLAIM must be a substring of your own claim line, or lcrest holds the rows your claim names.
- An empty TRACKER_main.txt means 0 moves (moves.py prints moves only).
- A header whose assert is a plain FABLE_STATIC_ASSERT fails ppid when lines are added above it (the typedef name carries __LINE__): pin it with
  FABLE_STATIC_ASSERT_AT(<old line>, ...).
- To regrade unchanged includers of a changed row, make a helper run whose rows equal orig/ and grade it with `tools/after.sh <helper> <run>`; do not
  hand the helper back.
- A thin row on a landed unit gains that unit's pick-any copies: postsim holds them under NF532-4; prove identity with coordinator/symeq.py against the
  landed unit's HEAD object (maze3/evidence/SYMEQ.txt).

## Facts found (verified by compile + grade unless marked)
- 0x00C46860 (~CRegionMap, held on R-NFB16-2) is the last landed object that references `??1PKCTRRedblackTree@@QAE@XZ`.
- The compiler-generated Maze constructors are emitted by their classes' Alloc units (three checked).
- 0x00C26240 is the +0x08-offset twin of CStreamBuffer::GetPoolData 0x00C26260. Inference only: +0x08 acts as a data offset there.
- The derive keeps proposing `??_E` alias slot lines for many landed vftable emitters; none taken (no precedent).

## Added at the end
- Scope items 0, 1 and 2 are complete (every open beh line named in the brief has a run). Scope 3 and 4 were not started.
- The "landed / applied / queued" states in the table are as the coordinator told me by message; I did not verify them.
- CAUTION for the next agent: wt_T1B2 at 59bd64cf37 has evdtor but NOT the mtdb, ora or maze3 sources (landed in the coordinator's tree, not committed
  when it moved the worktree). Do not base a run on those sources until the worktree moves again.
- sbuf re-checked at 59bd64cf37: libpk/CStreamBuffer.h is unchanged in the worktree and on main (same md5 as the copy I edited), the caller's GetData
  line and the Compute line are still in reloc_bindings, HEAD source unchanged; the row regrades RELOCATION_MATCH PASS strict and non-strict; ppid 4 same.
- tagger's one other-spelling witness pair is `?find@CGroupMemberMap@@QAEPAUSGroupMemberNode@@AB_K@Z` at 0x00812790 (self is the STLport _M_find):
  HEAD's own binder spelling, kept on purpose (DEBT 008138e0).
