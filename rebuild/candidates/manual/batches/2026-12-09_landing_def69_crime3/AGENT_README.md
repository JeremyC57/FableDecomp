# run crime3 (agent DEF69, 2026-12-09): set<long> erase(key) and equal_range on stlport/fable_map.h; RemoveCrime and SetTimeAsStopped bind them (PRIORITY nfb21, D-DEF64-4 and part of -6)

HAND_TABLE_CHANGES is empty. No shared-header, test, relabel, T3, catalog or descriptive change. Rows: 0x00639590, 0x00639250, 0x0065C146, 0x006BBE30
(all A's landed rows; checked 2026-12-09 against UNMATCHED_ROWS.tsv, pending/2026-12-09_b_authoring, batches/*acctB*/rows.txt and T3_PORT_QUEUE: no hit).

| row | self | what |
|---|---|---|
| 0x00639590 | unchanged `?erase@?$_Rb_tree@JJ...@std@@QAEIABJ@Z`; the address had no self_symbols line (insert) | row-local namespace std -> stlport/fable_map.h, explicit instantiation of the one member (POST_DEED_RANGE_OUTLINE + ERASE_KEY_DISTANCE + DISTANCE_INPUT_NOINLINE) |
| 0x00639250 | `...QAE?AU?$pair@U?$_Rb_tree_iterator@J@std@@U12@@2@ABJ@Z` -> `...QAE?AU?$pair@U?$_Rb_tree_iterator@JU?$_Nonconst_traits@J@std@@@std@@U12@@2@ABJ@Z` | the row-local one-parameter iterator model gave a self no caller binds; on the header the self is the spelling the caller 0x00639590 already binds (table line present at HEAD). `// Leaf:` was the stub `?equal_range@`, now the full symbol |
| 0x0065C146 | unchanged `?RemoveCrime@CTCVillage@@QAEXJ@Z` | row-local CCrimeSet + its same-TU stand-in erase body -> `std::set<long>`; the call binds the self of 0x00639590 |
| 0x006BBE30 | unchanged `?SetTimeAsStopped@CGameTimeManager@@QAEX_NAAJ@Z` | made-up CStopperSet_006bbe30 Insert / Erase -> `StopTimeIndexes.insert / erase` on engine/CGameTimeManager.h (FULL branch, used as it is) |

Names: the two STLport spellings are what VC7.1 emits for STLport 4.6 over set<long> (CTCVillage::PlayersCrimes and CGameTimeManager::StopTimeIndexes are
`set<long>` in ghidra_out/struct_layouts_egor.tsv; the same descriptive-by-library basis as 0x00638D70 / 0x00638EE0). SetTimeAsStopped is in both PDB name sets.

## The R524-1 trap in the size-optimised TU (F-DEF64-5) and how 0x0065C146 avoids it
RemoveCrime needs the tree erase(key) body visible (declared only: DIFFER 182v182, tried). In a `#pragma optimize("s", on)` TU the gained copies then come
out /Os-shaped and NEQ (first build: 8 new NEQ). Found by experiment: VC7.1 compiles the template members it instantiates at the end of the TU with the
optimisation in force THERE. So the row now (1) includes the STLport headers before the two size pragmas and (2) ends with `#pragma optimize("", on)`.
Result: every gained tree copy is EQ at its retail address (0x00639590, 0x00639250, 0x00638C30, 0x00638EE0, 0x00638D70, 0x004A9CB0, 0x0041C820,
0x0041C830, and _M_increment 0x004292C0 with FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27), and CVectorMap::LowerBound 0x0040F020, NEQ at HEAD, is
EQ too. The row bytes are unchanged. This also means `it != end` can be written naturally in such TUs (not applied to 0x0065A7A9 / crime2 rows here).

## Tables
- SELF_SYMBOLS: 2 lines (0x00639590 insert; 0x00639250 respell).
- TABLE_CHANGES: 3 deletes (`?erase@CCrimeSet@@QAEKABJ@Z` 00639590/0065c146; `?Erase@CStopperSet_006bbe30@@QAEXPBJ@Z` 00639590/006bbe30;
  `?Insert@CStopperSet_006bbe30@@...` 00512da0/006bbe30) and 1 add (the erase(key) spelling at 00639590, witness 0065c146). The insert_unique pair at
  00512da0 is already bound (witness 00514230). 00512da0 keeps three other made-up lines (witnesses 00638180, 0075dcf0, 006381a0: the next run).

## Gates (evidence/)
- Non-strict: RELOCATION_MATCH PASS x3 and MATCH PASS (0x00639250, as at HEAD) at head, new and after.
- Strict: 0x00639590 RELOCATION_MATCH (as HEAD); 0x00639250 LEAF_MISMATCH -> MATCH; 0x006BBE30 HEADER_POLICY -> RELOCATION_MATCH; 0x0065C146 HEADER_POLICY
  as at HEAD (row-local class models; lands non-strict, R-NFB11-3).
- relsym 0 problems (head, new, after). pk (worktree and main tables + run): 0 gained NEQ; 0x00639590 loses its HEAD NEQ (__distance) and is 8 EQ; 0x0065C146
  10 EQ / 1 NEQ (HasTC 0x004118C0, inherited from HEAD; HEAD had 3 NEQ). postsim 0 holds. purity genuine x4. passchk 0 bad. ppcheck 4 same.
  vtgate2 / vtmi OK. land_check pre PASS, rest PASS. witness: 6 of 6 table lines reproduced, 0 rows with a missing pair.
- Tracker (main, fresh before): exactly EXPECTED_MOVES.tsv (00639250, 00639590: split_unknown -> agree_std).
