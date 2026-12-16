# Agent B (PLAN4 round 5): state at the pause (2026-12-16, context)
S = /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad. Lane `$S/p4b/`. Earlier: PAUSE_STATE_round4.md .. _round1.
Worktree `$S/wt_p4b5` removed at the pause. Round-5 scripts: gate5.sh / dry5.sh / reset5.sh / commit5.sh (hard-code wt_p4b5: copy to *6
with W=$S/wt_p4b6). gate5p.sh = gate5 plus the PROC2 patches (replay form). dry5.sh calls `dry_check5.sh` (names14 dry_check plus step
dry4o: appends the kit's DATUM_WITNESSES / EINIT_ANCHORS / EINIT_THUNKS lines unmeasured before the tracker, so EXPECTED_MOVES = the gate's).

## Done this round
| commit | item | moves | status |
|---|---|---:|---|
| f636738b1d | P4B_TOOLS_PROC2 (step 4p measures + appends EINIT_THUNKS; test PASS; EP7 replay PASS) | 0 | APPLIED as 6230625ce2 |
| 5858b71368 | P4B_EP7 (17 R10 pairs; EINIT_ANCHORS 17 + EINIT_THUNKS 17) | 51 | queued; gated PASS at 6230625ce2 |
| 122427e4c7 | P4B_STL1 (C5 pilot: 26 targets + 2 hubs; 27 rows) | 28 | queued; gated PASS at ac4ced0eac |
| (notes) | probe5 hand-check: 0x00B2E630 in, 0x00781670 out to the self-row port pilot (accepted) | 0 | r7/probe/PROBE_NOTES.md |

## Open / next (coordinator order)
1. **Leftover pair kit** (PAUSE_STATE_round3.md item 4): 0x01228930 GGame (parents-first), 0x0122A460 (addend: T3 unless ruling),
   0x0122A9E0 / 0x0122A9F0 with includers as owners, P2 datums (GlobalSectionName binders 0x004CA390 / 0x004CAA00, GAME_REG_KEY
   0x00401FE0 via shared headers; 0x00CD3EF0 type change), EP3's R2 datums 0x013BABD0 0x013CA79C 0x013CAA38 0x013D2E2C. Claim any shared
   header with the coordinator first. Initializers left standin in EP6 (0x01224C99, 0x01223FC0, 0x01224C50) close only when the datum's
   table witness is the initializer.
2. **P4B_DN1** (R6 short note appended after the basis; exceptions = the R10 proven list).
3. STL1 follow-ons: 0x005B1A43 / 0x005B1A8D (T3: outside UI callers' _M_find copies differ; fix callers first); _S_maximum hub delete
   waits on the 0x00834FD0..0x0083B120 family's std scope; 0x00781670 in the self-row port pilot (comparator CCompareDefString<long>,
   const member-template find; probe5b emits the binder spelling with FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_NOINLINE).
4. From agent A's for_B.tsv (unopened): 0x00AA9330 (STLport vector operator= under row-local ??4CRetailChunkArray stand-in), 0x00A46420 /
   0x0064F885 counted pointers (D5), 0x006F5C10 _Rb_global<bool>::_M_decrement NEQ cluster, TransferableVector vftables (STL2),
   0x01241D68 float literal datum.

## Tools in the lane (reuse)
- `stl1/`: v2.py (private: wrap of a member in a row-local _Rb_tree), v5.py (member-template _M_find + explicit instantiation),
  chk.py (compile rows, report canonical DEF/REF and near misses), STL1.tsv / STL1b.tsv (respell_batch KIT files), rows.tsv.
  Flow: respell_batch prep KIT OUT; copy staged sources into the worktree; respell_batch build KIT OUT --kit-id ID; copy OUT (minus _work)
  to kits/ID; add hand TABLE_CHANGES; dry5.sh; gate5.sh.
- `tproc2/`: PROC2 test runs; `kits/P4B_TOOLS_PROC2/stage_pairs2.py` (pair-kit fixture without table adds).

## Traps learned this round
- A thin thunk of an anonymous static gets no table line (apply_table `dup` modulo hash); it closes through einit_thunks only.
  apply_table `replace` skips the dup check: known gap, never use it (coordinator).
- In-place pair kits have their thunks in OWNERS.tsv, not ROWS.txt; "kit row" checks must use rows.txt + FILES.tsv.
- Test scripts that cd into the worktree need an absolute OUT (a relative one lands inside the worktree).
- A member-template respell can clash at 6b with outside callers that already define the canonical spelling with other copies:
  run 6b-relevant census (orphan_check --symbols) before staging V5 rows of widely used trees.
