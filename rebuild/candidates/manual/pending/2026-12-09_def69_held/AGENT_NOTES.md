# Agent DEF69 hand-back notes (2026-12-09)

Work dir: /tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad/w23/agentDEF69. No git used; nothing written outside this dir.
Worktree wt_T1B2 was the gate base for every build (c5883efc2a per the launch message; not re-checked, no git). Read-only check of /home/user/FableDecomp at hand-back:
main's self_symbols.tsv already has the new selves of 00638180, 0075dcf0, 00519f50; main's engine/CThingMapManager.h and engine/CTCCameraPointScriptedSpline.h are
byte-equal to runs/crime4/HEADERS; none of crime4's four deleted binding spellings is left in main's reloc_bindings.tsv. So crime3, crime4 and destroy1 appear landed
(crime2 has no table trace to check). The RULINGS_NEEDED lines were written after the run messages.

## Runs (4), in hand-back order; all four are independent of each other's sources
| run | rows | state when I stopped | changes |
|---|---|---|---|
| crime2 | 0065ce56 0065c2d0 | handed back; coordinator: "landing now" | model ports onto std::set<long>; no table change; 0 moves |
| crime3 | 00639590 00639250 0065c146 006bbe30 | handed back; main's tables show its deletes applied | 1 self respell (00639250) + 1 self insert (00639590); 3 deletes + 1 add; 2 moves |
| crime4 | 00638180 0075dcf0 006381a0 00638340 | handed back | 2 self respells; 2 header opt-ins (ppid 30 same); 4 deletes; 2 relabels; 5 moves (one a side effect) |
| destroy1 | 00519f50 0051ac70 | handed back | 1 self respell (one-PDB name); 1 relabel; 1 move |
Each run dir: README.md (top lines first), RESULTS / SELF_SYMBOLS / TABLE_CHANGES / HAND_TABLE_CHANGES (all empty) / T3_PULL (all empty) / EXPECTED_MOVES, evidence/.
runs/EXPECTED_MOVES_ALL.tsv has every expected move. Every row was checked by rowchk.sh against UNMATCHED_ROWS, the B pools, batches/*acctB*/rows.txt, T3 columns 2 / 3.

## Scope state
1. nfb21 rest (D-DEF64-4, -5, -6): DONE (crime2, crime3, crime4). After them 00512da0, 00638ee0, 00639590 carry one spelling each (tracker simulation).
2. 0x00519F50: DONE (destroy1). 0x0055FC90 and 0x0070A570: NOT STARTED (DEBT.tsv has what each needs).
3. DEF68's debt: NOT STARTED. 4. Next queue lines: NOT STARTED.

## Resume steps for the next agent
1. Copy tools/, shim/, shimm/ and replace `agentDEF69` with your dir name. New tool: `tools/rowchk.sh <addr8...>` (ownership check of rows).
2. Per run, as DEF68's notes: mkrun.sh, edit rows/, grade_run2.sh (VS=new for quick loops), reasons.json, mkres.py (fix `old` by hand for a respell), mktab2.py
   `<witness>:<target>:<unique prefix of the new symbol>` (then fix its note text), SELF_SYMBOLS / EXPECTED_MOVES by hand, ppid.sh if HEADERS/, then
   `KEEP=1 OWNCLAIM="<substring of your claim line>" bash tools/allgates.sh <run>`; delete runwork/<run>_work/lvw_* and x/* afterwards (disk).
3. Start with DEBT.tsv top to bottom. For 0x008138E0 read DEF68's runs/tagger README first.

## Tool notes (new)
- When a row DIFFERs, vland leaves the object of its LAST flag retry in lvw_*: do not disassemble that one; compile with tools/cc.sh and diff that (ldiff.sh).
- DIFFER(AvB) prints ours v retail.
- A background-moved grade (when a coordinator message arrives mid-command) keeps running: wait for `EXIT` in grade_*.txt before the next step.
- lcrest's pk_head_<addr>.tsv came out empty once (crime4, a landing was running): postsim then reports false holds. Check `wc -c lc/<run>_rest/pk_head_*.tsv` and rerun lcall.sh + postsim.py.
- mkres.py needs lvw_new_ns objects: run it before cleaning.

## Facts found (verified by compile + grade / pk unless marked)
- Size-optimised TU + STLport templates: includes before the `#pragma optimize("s", on)` lines and a final `#pragma optimize("", on)` make every instantiated
  template copy come out as retail's /O2 copy (0x0065C146: 9 gained tree copies EQ, and CVectorMap::LowerBound, NEQ at HEAD, EQ too). Declared-only erase(key) gives DIFFER there.
- set<long> tree erase(key) 0x00639590 on stlport/fable_map.h needs POST_DEED_RANGE_OUTLINE + ERASE_KEY_DISTANCE + DISTANCE_INPUT_NOINLINE (+ ERASE_BODY, POSTINC) and
  FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27 for an EQ _M_increment copy (the declared-only increment makes __distance / range erase NEQ).
- RemoveGameMap 0x00638340 expands erase(key) in line with plain ERASE_KEY + ERASE_BODY + ERASE_KEY_DISTANCE (no forced inline needed); without the distance text VC7.1 calls erase(key).
- AddGameMapWithArea 0x006381A0 matches only with the insert written through an in-line SetGameMapActive(long) (by-value copy to a temporary): 340 v 348 bytes otherwise.
- 0x00519F50: FableWin.pdb has the fastcall _Destroy<CMapDesc> symbol; the retail world-map TU's STLport free templates are fastcall (/Gr).
- Inference only: 0x00638300 is the out-of-line SetGameMapInactive; 0x00AD3940 is some set<unsigned long> insert wrapper.
