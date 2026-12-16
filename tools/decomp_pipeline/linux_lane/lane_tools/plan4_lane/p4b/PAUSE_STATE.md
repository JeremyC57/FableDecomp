# Agent B (PLAN4 round 8): state at the pause (2026-12-16, context + container load)
S = /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad. Lane `$S/p4b/`. Earlier: PAUSE_STATE_round7.md .. _round1.
Worktree `$S/wt_p4b8` (removed at the pause if the container allowed; check `git worktree list`). Round-8 scripts: gate8.sh / dry8.sh
(+dry_check8.sh) / reset8.sh / commit8.sh (all on wt_p4b8; for round 9 copy with the worktree name changed).

## Done this round
| commit | item | moves | status |
|---|---|---:|---|
| (message) | first report: C5 sizing (48 left, all port class), choice C5 batch, 6B-R1 count (2 measured same-kit pairs, both parents-first) | 0 | sent |
| d102c25a98 | P4B_STL4: 10 C5 port-class units onto stlport/fable_map.h + the STL3 follow-on 0x008843F0 tree unit (0x00884120 / 0x00884490 widened, 0x00884830 access letter); 13 T3 lines | 18 | queued; gated PASS at 34559f751c (run 2) |

## Coordinator ruling STL-R2 (on origin, PLAN4 6.4), to follow
1. C6 (P4B_STL2) next.
2. 0x006F5C10 = its own truth-fix kit AFTER C6's first gate, never folded into C6. Measure now without a kit: compile all 30 includers
   (`grep -rl CCreatureActionBase_StatRegisterClass_006f5c10 rebuild/src`) with `#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY`
   added to 0x006F5C10 (line 35; lane text `$S/p4b/stl4/port/006f5c10.cpp`, measured: leaf LEAFEQ PASS, pk 43 EQ/1 NEQ -> 44/0). An includer
   passes when its leaf is EQ and the only COMDAT differing from HEAD is the now-EQ `_M_decrement` copy; generate LEAFEQ lines naming it;
   README: NEQ copies before/after over the 31 objects, landed rows already using DECREMENT_SIZE_BODY, E1 cluster (b) rows unblocked.
3. Two-callee LEAFEQ (0x00991350): FOUND: the limit is respell_batch's composer only (`if not selfm and len(calls) == 1`, respell_batch.py
   ~line 307); gate step 7d takes one LEAFEQ.tsv line per map pair (P4B_STL3's 0x0042C058 / 0x00A61360 / 0x0122A9F0 carry 2 lines each).
   So no tools kit: write 0x00991350 by script into the next kit (two LEAFEQ lines head_leaf=new_leaf, map pairs for 0x00990DC0 /
   0x009901D0; port text `$S/p4b/stl4/port/00991350.cpp` = mk.py C set; TABLE_CHANGES add/delete as respell_batch would; 2 moves).
4. R7b sizing for the C6 report (measured, no build): table reloc_bindings.tsv has 52 `_M_lower_bound/_M_upper_bound` lines with the
   node-base return (48 targets) v 2 with `_Link_type`; census: 53 addresses spell the node-base return, bound by 43 self rows + 51 binder
   rows (94 distinct rows); stlport/fable_map.h direct includers: 1513 rows/tests + 160 headers (transitive larger). Waiting rows from
   STL3/STL4: 0x006F0C70 0x006F0CF0 0x00813200 0x006F2760 0x006F27B0 0x00813530 (STL3), 0x0059AF83 0x005F8992 0x005F89B7 0x00A614B0
   0x00AD5630 (STL4).

## C6 pilot P4B_STL2 (in flight, nothing committed)
- Lane `$S/p4b/stl2/`: gen.py (drafts `template void std::vector<T >::_M_clear();` self ports from `$S/p4b/c6_selfother.tsv`, the
  190 C6 vector rows whose self is a stand-in; 173 have the canonical in the census), canon.tsv (29 drafted, full canonical), run2.sh
  (probe + pkscreen), probe.py / p.sh / pkscreen.sh (stl4 copies on stl2/obj).
- Probe results (29 drafted `_M_clear`): LEAFEQ PASS 0 gained NEQ: 0045bce4 0045c75b 00461eaf 00462595 00462f42 00471f52 0076b1a0
  (7); LEAFEQ FAIL 004786ac 008aca50; new self missing 00478a02 004eb80e 00cd325f; COMPILE FAIL the rest (shared engine/<X>Def.h headers
  need their FABLE_RETAIL_* opt-ins; not yet inspected: the container was being shut down).
- Next: inspect one compile fail (0x0046EE0A, CQuickAccessItemButtonGuiDef) for the needed opt-in defines; the 18 SKIPped (nested /
  template element types) by hand; then 40 addresses -> respell_batch (stl4/build4.sh pattern) -> dry8 -> gate8. Threshold 30 %.
- for_B items still to fold: 0x00AA9330, the 3 TransferableVector vftables (T3 per A-R2), 0x00A46420 / 0x0064F885 (D5), 0x01241D68.

## Tools (round 8)
- `stl4/`: mk.py (draft a header port from HEAD: strip std blocks, keep element types, defsets A/B/C/D), probe.py (AUTO self), run.sh,
  try.sh (A,C,B,D), chk.py (callee reaches R7 canonical), assemble4.py, build4.sh, compose4.py, STL4.tsv, rows4.tsv, final/, T3_ADD.tsv.
## Traps (round 8)
- respell_batch proves an unchanged-self binder by leafeq only with ONE callee pair (else objeq, which fails on header COMDATs).
- A binder self respelt onto its PDB spelling can clash at 6b with a landed caller unit's own pick-any copy (0x00ACDB80 / 0x00BD2A90).
- The header's bounds opt-in gives `_M_lower_bound` the node-base return; R7's canonical for V3 / CANON_CONSTRUCT callees is `_Link_type`
  (hold those for R7b).
- A port that keeps a short-args leaf needs NEWSELF given explicitly (AUTO matches the Leaf prefix).
