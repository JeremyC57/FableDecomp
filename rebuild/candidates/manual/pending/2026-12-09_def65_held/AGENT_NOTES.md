# agent DEF65 hand-back (2026-12-09)

Five runs, 17 rows re-ported onto shared headers, 0 self respells, 0 rows pulled or held back by me (mainsb carries 4 NF532-4 findings that need the identity waiver mainsa got), expected tracker moves: none (runs/EXPECTED_MOVES_ALL.tsv is header-only).
No git was used; nothing was written outside $A. Object trees are deleted; each run keeps rows/, orig/, head/, HEADERS/, evidence/, README.md.

| run | rows | tables | header | state |
|---|---|---|---|---|
| mainsa | 0x00EEA020 Follow Main, 0x00EEA460 Wait Main, 0x00EE8FE0 WatchForHeroDeath | 2 deletes | none | landed by the coordinator at main 115b4dc947 |
| mainsb | 0x00EEA7C0 Dig, 0x00EEB7B0 Picklock, 0x00EEC890 OpenChest, 0x00EEC410 GiveChest (Mains) | 2 deletes | none | handed back; 4 NF532-4 holds with identity proof (FLAGS F-DEF65-3) |
| hover3 | 0x00743E20, 0x007440D0, 0x00744250, 0x008EA500, 0x008EA8A0, 0x008EA930 | none | NCreatureMode_CModeHoverBase.h (2 opt-ins, asserts pinned) | handed back, 0 holds |
| hover4 | 0x008EA3F0, 0x008EBB50, 0x008EBC90 | none | identical to hover3's | handed back, 0 holds; strict LEAF_MISMATCH on the two __find_if rows (RN65-1) |
| hover5 | 0x008EACB0 OnActivate | none | hover3's + opt-in HOVERSTATE_CTORS (superset) | handed back, 0 holds |

Landing order: mainsb is independent. hover3 and hover4 in either order (same header file). hover5 after them (its header is a superset; it can
replace theirs).

Verified (gates / byte grades in each run's evidence/):
- every row grades MATCH or RELOCATION_MATCH with its test passing, non-strict, at HEAD and new; strict PASS for all but 0x008EBB50 / 0x008EBC90.
- header ppid: every landed includer preprocesses identically (logs/ppid.txt per run).
- mainsb's four gained NEQ copies are byte- and reloc-identical to copies landed objects carry (evidence/SYMEQ.txt).
- hover5's header is a superset of hover3's: the nine hover3 / hover4 rows preprocess identically under either (runs/hover5/evidence/SUPERSET_hover3_hover4.txt).
- with the `// Leaf:` line = full symbol the two __find_if rows grade strict PASS (runs/hover4/evidence/ALT_FULL_LEAF.txt).

Inferences (not proven by a gate):
- the predicate member names MvDir / Type / Vel and the constructor parameter names are descriptive.
- the PDB slot spellings in NAME_FIXES.tsv fit the seven selves at 0x007E72E0..0x007E7480: taken from the witness derive output and the class header; I did not
  re-port those rows, so the respell is unproven at the byte level. The two slot-0 entries (??_E v the landed ??_G selves) are a flag, not a fix (FLAGS F-DEF65-9).
- D-DEF65-2's expectation that the other STL rows follow hover4's pattern is a guess; none was opened.

Not started: see DEBT.tsv (UpdateHoverAnim 0x008EA9F0 read only; seven hover STL / helper rows; 0x008E3720; beh66..beh60; all of nfb21 rest; D-DEF64-2 / -3; 0x00519F50).
Files: DEBT.tsv, HELD.tsv (empty), FLAGS.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, RULINGS_NEEDED.tsv, DESCRIPTIVE_NAMES.tsv, FOLD_LIST_ADDS.tsv (empty), runs/EXPECTED_MOVES_ALL.tsv.
