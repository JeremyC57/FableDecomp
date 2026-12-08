# Agent DEF56 (2026-12-08): naming lane after DEF55 (worktree wt_DEF56)

## Status
Runs in `runs/` (land_scripted format as DEF55: README.md, rows.txt, rows/, orig/, head/payload.json, RESULTS.tsv `ACCEPT`, TABLE_CHANGES.tsv,
EXPECTED_MOVES.tsv, evidence/; ta also SELF_SYMBOLS.tsv, relabel.tsv, DESCRIPTIVE_NAMES.tsv, tests/; tb / ib tests/).

| run | rows | what | moves | lands |
|---|---|---|---|---|
| ta | 1 | 0x00593AC7 self: made-up `?OnReadFinished_13@@YIXPAUCActiveFile@@@Z` -> the STLport map<long,NUISystem::CComponent*> tree destructor `??1?$_Rb_tree@J...@std@@QAE@XZ` (descriptive line); helper13 line deleted; strict HEADER_POLICY -> RELOCATION_MATCH PASS | 1 (0x00593235) | yes |
| tb | 1 | the binder 0x00589C55 onto the shared std::map; `??1CComponentByLongMap@@QAE@XZ` line deleted, `~_Rb_tree` line added (witness 0x00589C55) | 1 (0x00593AC7) | **held**: T3 nf334 (Q56-1) |
| ib | 14 | 14 of 0x004292C0's made-up binders call `std::_Rb_global<bool>::_M_increment` through fable_map.h (`FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29`); 14 deletes | 0 | yes |
| ic | 6 | the other 6 binders (0x0065A1FD also onto the shared bitset<274>); 6 deletes | 1 (0x004292C0) | yes |

**Landing order:** ta, ib, ic (tb after ta, when Q56-1 allows). ta and ib/ic are independent (no shared file, header or table line); ic's move
needs ib landed first (all 20 binder lines gone). Stacked tracker (runs/TRACKER_stack_all.txt, all four): exactly 3 moves
(runs/EXPECTED_MOVES_ALL.tsv); without tb (TRACKER_stack_without_tb.txt): 0x004292C0 and 0x00593235 only.
No header changes (no hdrcheck2 / includer proof needed). No `// Flags:` line changed (catalog CompilerFlags unchanged for all 22 rows). Binding table: 22 deletes + 1 add (tb); 41,952 -> 41,931
lines; multi-target symbols 21 -> 21 (x/trk_all/tab). The 0x00593AC7 line of EXPECTED_MOVES_ALL.tsv happens only if tb lands.
No T3_PULL: no run answers a T3 line; tb is held by one (exact line in runs/tb/README.md).

## Hand-back checks (per run README for detail)
- Grades strict + non-strict, HEAD and new; relsym; ppcheck; vtgate2 / vtmi; pk_all v HEAD; pk_all against the main repo's current bindings
  (evidence/PK_MAIN.txt, FABLE_ROOT=/home/user/FableDecomp): the same verdicts as the worktree for every object; tracker (trkrun, descriptive
  line simulated); witness stage; land_check pre (stops at the claim line) + lcrest (PASS for ta / ib / ic; tb holds on T3 nf334).
- NEQ copies:
  - ta: none. tb: none (gains `_M_erase` / `clear` / `~_Rb_tree` EQ at 0x00592BCE / 0x00593235 / 0x00593AC7; the shared NOADDR COMDATs are
    symeq-identical to ta's object; clear's hash = DEF55's 0x005F519F EQ copy).
  - ib: none, no gained symbol. ic: four NEQ, all HEAD's (0x00463334: `??8?$CBasicString@D@@QBE_NPBD@Z`, the map<CCharString,long> `find`;
    0x005B406D: `?HasTC@CThing@@...`, CVectorMap `LowerBound`): symeq-identical to the landed HEAD object of the same row; none new.
- Object-level gate for the one new binding (`~_Rb_tree` of map<long,NUISystem::CComponent*> at 0x00593AC7): census of 126 sources (DEF55's
  map census, the engine/CTCInventory.h includers, every source naming the map / pair type or the made-up spellings), 0 CLFAIL: no landed
  object defines or references it (nor `~map`). Definers after ta + tb: those two objects, EQ. No RETAIL_DISCARDED. Positive control
  (tb/evidence/CENSUS_positive_control.txt): the same census pipeline with the bound `clear` spelling added finds it defined in 0x005F519F,
  0x00628000 and 0x00625ED0, as DEF55 recorded.
- Final rerun just before hand-back (BEH66 lands concurrently): pk_all against the main repo's bindings for every object of ta / tb / ib / ic
  (PK_MAIN.txt, no difference from the worktree) and ppcheck against the main repo's include tree (all same); every orig/ file equals the
  main repo's current file and every deleted table line is still in the main repo's table.

## Learned
- Naming an STLport container destructor: compile the binder on the shared header and read which spelling VC7.1 calls; here the implicit
  `~map` expands and `~_Rb_tree` (with `~_Rb_tree_base` inlined) is called out of line in a /Os TU. A retail `jmp <tree dtor>` stub right after
  the container's other COMDATs (0x00593EE9; 0x0045358B for the set<EWeaponClass> tree) is the unreferenced `~map` / `~set`.
- An explicit instantiation of a destructor (`template X<...>::~X();`) works in VC7.1 and emits only that COMDAT (+ the inlined base parts).
- `FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29` is the clean way for a binder to call 0x004292C0 by its STLport spelling: the specialisation is
  declared noinline and bodiless, so the TU emits no copy. A test that links such a row must emit the body itself (take its address).
- land_check's t3_mentions reads only the address / unit columns: a row named only in a T3 line's reason text is not held.

## Process disclosures
FLAGS.tsv F56-1 .. F56-7. No gate tool or land_check patched; tools changed are agent copies under gen/ (paths to DEF56 only).
