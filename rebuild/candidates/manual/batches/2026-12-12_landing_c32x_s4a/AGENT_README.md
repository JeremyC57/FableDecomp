# C32X run s4a (new row): 0x00C371C0 CGridCursor::Update (Codex pass 32), land AFTER s4ai

| Row | Leaf | Test |
|---|---|---|
| 0x00C371C0 | `?Update@CGridCursor@@QAEXJ@Z` | Codex test as a link test (links the row object), PASS |

- **Source:** Codex pass 32's port, unchanged. It is written on HEAD's libpk/CGridCursor.h: s4ai shows that header is already in HEAD, byte-identical to Codex's composed patch result, so no header edit ships.
- **Grades:** strict RELOCATION_MATCH PASS and plain RELOCATION_MATCH PASS. Purity genuine/genuine, no banned text, pk 4 NOADDR plus the leaf, link 0 duplicates (evidence/GATES.txt, GRADE_*).
- **Name:** no PDB set has it. It is the libpk light descriptive name in HEAD's header: DESCRIPTIVE_NAMES has one line, basis `style`.
  - The sole caller is the callback slot 0x00C2A479 (s4ai's 0x00C2A470), which passes its flag.
  - The function recomputes the cell from GetCell 0x00C36B90 and rebuilds or posts through UpdateCell / PostFraction.
  - MANIFEST_RELABEL: CTCTavernGame_OnStateUpdate -> CGridCursor::Update.
- **Test:** Codex's test as given LINK_FAILs: it defines Update a second time, and three value helpers are unresolved.
  - The run's test adds `#define FABLE_TEST_LINK_SUBJECT`, so it links the row object.
  - It adds plain test doubles for the three landed helpers it calls (0x00C25790 GetXY, 0x00C46DC0 operator==, 0x00C25730 operator!=).
  - It passes under the grader.
  - Gap: work/tt.py's standalone /Od compile of the test ran over 5 minutes, so I stopped it; the grader's own test run passes.
- **Gained / postpk:** the postpk replay with s4ai and s4a landed (evidence/POSTPK_S4AI_S4A.txt) has 0 failing rows: 4 NOADDR notes, none reachable.
  - fx/gained.py on that replay's pk file: 0 holds (evidence/GAINED.txt).
- **Table:** TABLE_CHANGES has 6 `add` lines, the relocation identity pairs of the new row (witness 00c371c0).
  - The `?GetXY` -> 00c25790 pair is left out, because s4ai's replace (witness 00c36ea0) creates it.
  - tabsim of s4ai then s4a: 0 misses (evidence/TABSIM.txt). No HAND_TABLE_CHANGES. No catalog flag change.
- **Tracker:** alone (evidence/TRACKER_SIM.tsv), the row shows 5 new splits, because the helpers still carry HEAD's names.
  - In the group sim with s4ai (evidence/TRACKER_SIM_GROUP.tsv), 24 real moves and 0 new splits.
  - EXPECTED_MOVES: 0x00C371C0 standin -> agree_descriptive (work/movesplit.py; s4ai holds the other 23).
- DEBT: none. NAME_FIXES, BOUNDS, T3_PULL: none (T3_GREP: no line for 00c371c0).

## Landing order
s4ai first, then s4a, as one group.
