# WFB1P3 — wfb1 POOL_3 (11 baked_address rows, mixed targets) — 2026-12-01

Verdicts (VERDICTS.tsv; every row probed with a compile): ported 7 / header_lane 3 / held 1.

- ported (batches/B3, 7 units, each its own unit, kind `-`): 0x0088E340, 0x00AEAAD0, 0x00AF89A0, 0x00B49640, 0x00C0C930, 0x00C5E420,
  0x0122AAD0
- header_lane: 0x00739DD0 (F-B3-1, a new header engine/CAnimFilterOf2Groups.h, overlay proven), 0x0122AC70 / 0x0122AD40 (F-B3-2, an
  add-only opt-in on engine/CDynamicObjectHeap.h, overlay proven)
- held: 0x00C1EC60 (RN-B3-2 / F-B3-8: the datum has only an invented name; a ready draft passed every gate and waits for the ruling)

## What the rows are and how each address now arrives
| row | baked | what it is | fix |
|---|---|---|---|
| 0x0088E340 | 0x013BD804 .data | GetRegionName's empty-string return | `CCharString::NullString` (fable_string.h opt-in) |
| 0x00AEAAD0 | 0x013D2E10 .data | GetRandomSeed's seed word | `extern unsigned long NParticleEngine::RandomSeed` (Ego_d) |
| 0x00AF89A0 / 0x00B49640 | vftables 0x0129F638 / 0x012A20FC | the out-of-line ~CDynamicObjectHeap<24,853> / <56,16> | the template destructor on engine/CDynamicObjectHeap.h, explicitly instantiated |
| 0x00C0C930 | 0x01440030 .idata | an MFC-style CString::MakeLower (T3 nf415) | `_strlwr` through a dllimport declaration |
| 0x00C1EC60 | 0x0143BB3C .data | a virtual returning the address of a static CString | HELD: only the invented name `g_CString_0143bb3c` exists (RN-B3-2) |
| 0x00C5E420 | vftable 0x012B90E8 | ~CSalEvent (GameCODA) | the header-inline destructor of engine/CSalOutputKS.h, qualified-call harness |
| 0x0122AAD0 | vftable 0x0129CBBC | atexit destructor of CNavQuadTree::BlockedNode | explicit destructor call on the header static; inline ~CANavQuadTreeNode |
| 0x00739DD0 | vftable 0x0122FFCC | implicit ~CAnimFilterOf2Groups | needs a new header (F-B3-1) |
| 0x0122AC70 / 0x0122AD40 | vftables 0x0129F638 / 0x012A20FC | atexit destructors of the two static heaps | need the inline destructor body in the header (F-B3-2) |

## Run dir batches/B3 (land_scripted; RESULTS.tsv verdict ACCEPT x 7)
No header change, no includers (evidence/includers.txt). orig/ sources AND tests cmp-equal to the repo files (checked after the last
gate of the final run). One edited test: tests/0088e340_test.cpp, the linked test T3 nf415 line 3164 asks for (it links the row object
and supplies CWorldMap::GetLoadedRegion, the ?CRegions_GetEntry stand-in and CCharString::NullString; PASS on the new row, and by design
it cannot pass on the HEAD row, whose typed-in address is not &NullString). The other 6 HEAD tests are standalone and PASS on both sides.
The landing marker was checked before every base, orig copy, lock and compile and was absent at every check.

Order of work, so the evidence dates make sense: B3 was first graded with 8 rows; the slot check then changed 0x0122AAD0 (below) and
every gate was re-run; then 0x00C1EC60 was pulled to `held` (NF415's HOLD_ROWS line for it) and 0x0088E340 got its linked test, and
every gate was run a third time on the final 7 rows. All evidence in the run dir is from that third run; 0x00C1EC60's own gate files
from the second run are in evidence/held_00c1ec60/ at the top of the folder.

Gates (evidence under batches/B3/evidence/; all re-run on the final rows after the one row change noted below):
- vland --recheck-landed HEAD v new (vland/vland_B3{h,n}.txt): HEAD 6 RELOCATION_MATCH + 1 MATCH, new 7 RELOCATION_MATCH, test PASS x 7 both
  (HEAD with the HEAD tests, new with tests/0088e340_test.cpp for that row).
- strict r449d (vland/strict_B3{h,n}.txt): HEAD HEADER_POLICY x 4 -> new x 1 (0x0088E340, both sides: its CWorldMap local model, not
  touched; pk on its new object 0 NEQ). Not worse anywhere, better on 3.
- leaf compare, relocation-masked (maskcmp/, tools/maskcmp.py): MASKED_EQUAL on all 7, 0 differing bytes outside relocation fields, every
  HEAD relocation kept at its offset and type, and exactly ONE new relocation per row, a DIR32 whose HEAD immediate is the baked address
  (SUMMARY.txt lists symbol, offset and the immediate). objcmp's plain line reads RAW_DIFF / RELOC_OFFSETS_DIFF for that reason. `.drectve`
  equal on all 7.
- the new relocation's target is the baked address: callee pairs differential (callee/*_diff.txt) and absolute (callee_abs.txt: every new
  pair SELF or TABLE except the two adds, NOT_BOUND until TABLE_CHANGES applies).
- purity (purity.tsv, tools/purity1.py over crawl/purity.py): before baked_address x 7 (each with its address), after genuine x 7.
- pk_all --leaf on every new object (pk/): 0 NEQ, `# leaf` names each self. With retail addresses for the gained copies (pk_addrs/,
  addrs.tsv: vftable slot-0 values read from Fable.exe): ??_G<24,853> EQ at 0x00AF8A40, ??_G<56,16> EQ at 0x00B49710, ??_GCSalEvent EQ at
  0x00C5E440, ?Close@CSalEvent EQ at 0x00C5E130, ??_GCANavQuadTreeNode EQ at 0x00A19C00, ??_GCNavBlockedQuadTreeNode EQ at 0x00A7D990.
  NOADDR (leafref n, reach n): ??1CANavQuadTreeNode, ??1CNavBlockedQuadTreeNode (pick-any, 11 bytes each) and the strong harness
  ?DestroyCSalEvent@@YAXPAVCSalEvent@@@Z.
- vftables (witness501s slots_obj + derive on the new objects; slot_summary.txt, slot_PAIRS.tsv): 4 objects emit a vftable, each resolved
  single_line to the baked address. <24,853> and <56,16>: 2 slots = retail's 2. CANavQuadTreeNode: 23 slots = retail's 23 (21 resolve to
  retail's targets as tabled / self / purecall pairs; slots 1 / 2 are the FableWin GetNeighbours spellings whose targets carry a stand-in
  self: D-B3-1, RN-B3-1). CSalEvent: 1 slot, no RTTI table to read; Fable.exe holds 0x00C5E440 at 0x012B90E8 and the emitted ??_G is EQ there.
  - The first draft of 0x0122AAD0 emitted a 16-slot table (the header's slots 16..22 are behind FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS).
    The slot count check caught it; the row now defines that opt-in and every gate was run again (first-run slot files:
    evidence/first_run_16slot/ at the top of the folder).
- name_gate like for like (name_gate/SUMMARY.txt): PASS on 3 (was FAIL), fewer FAIL lines on the other 4. Never worse.
  0x00C5E420's one line is `self agree_unverified` until DESCRIPTIVE.tsv lands; 0x0122AAD0's is its unchanged stand-in self.
- laymove r3 (layout/laymove.tsv, 7 lines, all numeric): SAME_OFFSET for m_handle (0x00C5E420), World (0x0088E340), p0 (0x00C0C930) and the
  CSalEvent sizeof pair. 3 sizeof lines DIFF: a 4-byte vptr-only HEAD stub against the header class (NF531-2 / RN571-4): no row uses
  sizeof, the only touched member is the vptr at +0, retail sizes in layout/SIZES.tsv (Ego_r: 20504, 928, 16).
- definer link with planted control (link_B3.txt, link_B3plant.txt; expectations written first in link_B3_expected.txt): sets are the 7
  objects plus the 5 landed rows outside the run whose self the new objects define (link_definers.tsv). HEAD 1, new 1 (the same line, a
  HEAD duplicate between two outside rows: D-B3-4): 0 new duplicates. With the plant: 2 / 2, each side reports its planted strong symbol.
- table (rederive.txt, apply_table_dry.txt): 4 lines the rows witness no longer reproduce -> 4 deletes; 2 new leaf pairs untabled -> 2
  adds (?RandomSeed@NParticleEngine@@3KA Ego_d; __imp___strlwr import-table name); 5 slot adds (R495-2), each a PDB spelling folding to or
  equal to the target's self; every other new pair is tabled under another witness (NF517). apply_table --dry: add 7, delete 4, misses 0,
  multi-target 21 -> 21. HAND_TABLE_CHANGES.tsv: header only.
- old-spelling census (census.txt): the 4 deleted symbols and the old selves are declared by no other landed source or header, and no
  other table line carries them.
- tracker dry run (tracker/: trk_sandbox25 base and B3 run on one tree, REPO_STABLE stamps equal; expected_written_before_run.txt):
  status moves = EXPECTED_MOVES.tsv exactly (8): 00af89a0 and 00b49640 agree_unverified -> agree_pdb, 00af8780 split_fixable -> agree_pdb,
  00c5e420 standin -> agree_descriptive, 013d2d2c split_unknown -> agree_unverified, new records 013d2e10 agree_pdb and 01440030 agree_std,
  and 00ca4d60 standin -> agree_unverified. Narrowings: 00b48e10 3 -> 2 (it does not close: its own self is the UAEXXZ spelling, the PDB
  has EAEXXZ; F-B3-7), 0099a300 31 -> 30. 0 new splits. Totals: agree_pdb 32,802 -> 32,806.
  - The moves need the hand-back's other files applied before the compare: 00c5e420 -> agree_descriptive needs DESCRIPTIVE.tsv and
    relabel.tsv, the two heap rows -> agree_pdb need relabel.tsv (catalog ~CDynamicObjectHeap), the two new datum records need the
    TABLE_CHANGES adds. My dry run applied all of them (tracker/spec_B3.json: relabel, descriptive, table_add_file).
  - 00ca4d60 was NOT in what I wrote before the first run: it is a side move (D-B3-5). I added it to EXPECTED_MOVES.tsv after seeing it and
    say so in expected_written_before_run.txt; the second run (after the LOADSLOTS change) and the third (7 rows) were predicted in full.
- T3 (T3_PULL.tsv, evidence/T3_SCAN.txt; 12 lines): close nf415 0x0088E340 (line 3164: literal and linked test both done) and nf287
  0x00b48e10 (line 72); pull_and_restore nf404 line 3112, nf415 lines 3166 / 3167 (each names an address outside this pool too; 3167 also
  names the held 0x00C1EC60), the two nf303 census lines of relocation targets, and five lines found by a wider grep than t3scan (any
  column, with or without 0x; slot targets and gained-copy addresses): nf324 2414 / 2415, route4-identity 1764, nf404 3110 / 3123.
  Four B3 rows are named in T3 column 2 (0x0088E340, 0x00AEAAD0, 0x00C0C930, 0x00C5E420): the lander needs its T3 release for nf404 /
  nf415 or it holds them.
- HEADER_QUEUE.tsv (grep of the rows, their targets and the headers B3 includes): one line, 26 (NF525, engine/CANavQuadTreeNode.h:
  declare GetNeighbours ... for 0x00A19B50 / 0x00A19B60 ...). B3 does not do that item: 0x0122AAD0 only includes the header with existing
  opt-ins, and the two GetNeighbours slot pairs it emits are the ones withheld (D-B3-1).
- PDB attribution (pdb_sets.tsv, exact-line counts in the three sets): the two ??1 heap selves FableWin only (one PDB); Release EAEXXZ
  Ego_r + FableWin; RandomSeed, NullString and the three RTTI vftables Ego_d only; ??1CBaseClassNonCopyable@@MAE@XZ Ego_r + FableWin;
  no set has ??1CSalEvent, ??_7CSalEvent or the `2V` BlockedNode spelling (nor the held row's g_CString_0143bb3c).
- hash-keyed lists (hash_lists.txt): no line for any of the 7 HEAD sources in 54 oracle / naming lists.
- catalog: relabel.tsv / CATALOG.tsv (3 lines): the two heap rows were labelled as the constructor, 0x00C5E420 was a placeholder.

## Things the coordinator should know
- HEAD had moved from the brief's cbb7c9c1c5 before I started (my base reads agree_pdb 32,802, as WFB1P1's did); orig/, head/payload.json and
  both tracker runs were taken on that tree and the stamp did not change during my work.
- Harness symbols: ?DestroyCSalEvent@@YAXPAVCSalEvent@@@Z (strong, not retail), as WFB1P1's rows and 0x00459ABE.
- 0x00AF89A0 / 0x00B49640 define the destructor body in the row; the two atexit rows that need it inline went to the header lane
  instead of copying it (RN-B3-4 asks which reading the coordinator wants).
- I could not re-read the GameCODA SDK library (not on this lane): the ??1CSalEvent basis is NF404's record (RN-B3-3).
- tools/: WFB1P1's toolkit with the folder changed, plus cl1.py (one-file compile into my work dir, for compiler errors) and a gates2.sh
  that takes per-row --addrs. tools/PATCHES is empty (no lane tool patched). I did not use q.py.
- work/ keeps logs, the two tracker record dumps and the last objects; nothing of work/ is part of the hand-back. Compile dirs and
  tracker sandboxes were cleared with clean.py (free space stayed at 1.1 - 1.4 GB).
- Claims: COORDINATION_CLAIMS.tsv line 921 (wfb1 pool 3) names all 11 addresses; the lander closes it.
- NF415's HOLD_ROWS.tsv (pending/2026-11-25_nf415_handback) has a line for four pool rows: 0x0088E340 (fixable, linked test wanted: done),
  0x00AEAAD0 ("no name evidence": the Ego_d carved set now has ?RandomSeed@NParticleEngine@@3KA), 0x00C0C930 (IAT slot = _strlwr: done; the
  class re-model is F-B3-3) and 0x00C1EC60 (invented name only: held).
- Locks: WFB1P3 on the 11 pool rows, released at hand-back (LOCKS.txt).
