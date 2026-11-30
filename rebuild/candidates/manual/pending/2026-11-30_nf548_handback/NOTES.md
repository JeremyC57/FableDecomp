# NF548 notes (2026-11-30)

Folder: /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF548. Lock owner NF548.
Tools: NF546's tools/, hptools/, hp18tools/, tracker/, input/ copied (agentNF546 -> agentNF548, W501_OWNER NF548; NF546's tracker/out cleared
with clean.py). New: tools/screen548.py (screen546b fork: agents NF524..NF546, own locks NF548, F546-10's three named examples whitelisted),
tools/genf1_548.py (F544-13 texts), tools/mkhead548.py (head/payload.json), tools/recs548.py (run-dir records), tools/chain548_f1.sh /
chain548_lk.sh (link, callee, layout, non-strict vland), tools/laymove548.py (layout check for class-move rows: layout541 cannot pair a
stand-in class with the real one), tools/leafeq548.py (leaf bytes read at each object's own leaf).

## HEAD
- Read and drafted only (no compile, base, orig/ or lock) until "HEAD moved" (16462820bf, NF545 + NF546 landed, agree_pdb 32,408).
- Marker absent at every base. base1 (work/trk/base1): REPO_STABLE, agree_pdb 32,408, the coordinator's figure.
- orig/ copies were taken after the move (work/orig_all: 203 sources + tests).
- None of my rows' sources (the 6 F1 rows, 2 thin includers and 10 item-1 rows) names an old spelling of r29/nf545_546_spellings.tsv.
- No row re-adds a DERIVED_UNAPPLIED_SLOT_PAIRS line (grep of the file: no line names a GetChunkInfo pair or an F1 address).

## Screen (item 1)
- screen548 on 16462820bf: P5a pool 1,330, pass 896. hdrtest544 + --swap on the pass set.
- Mine (klass < "CF"; empty klass only with header < "CF"): 807 rows. Discriminating pass_hdr_new: 195 (183 flip to hold_header_old, 12
  to manual_hdr_other). The 8 nested / namespace rows the text test cannot see were skipped. Pool: evidence/screen/pool548.tsv.
- Ranking (advisor): rows whose PDB spelling the table already binds to the address from a landed caller came first. 49 of the 195
  are such class-move rows. Their port only respells the definer, and the caller's switch set is a landed includer.
- The CCreatureAction / CAIStateGroup / CCombatSequence member rows were read but not probed. Their bodies run on row-local CThing
  interface models, and each is a full re-author (FAMILY_YIELD).

## Order
F1 (F544-13) first, as the shake-down of the copied pipeline. Then A1 / B1 / C1 (item 1), and A2, held (below). F544-1..11 were not reached.

## Run dirs (15 rows; all full gates, R521-2)
| run | rows | units | tracker | table |
|---|---|---|---|---|
| F1 | 00aa9ad0 00aaaa10 00aaaa60 / 00abfbf0 00ac0ab0 00ac0fc0 | two (definer + its ctor and CreateNewInstance emitters as binders) | +2 (rtti_identified -> agree_pdb) | 2 replace lines (apply_table --dry: misses 0, multi-target 21 = 21) |
| A1 | 006b2be0 006b2bf0 004349f0 004349d0 0088b6e0 009e9c60 | own | +5 closed, 004349d0 narrowed 3 -> 2 | none |
| B1 | 00b2fbf0 009cbb80 | own | +1 closed, 009cbb80 narrowed 3 -> 2 | none |
| C1 | 00647308 | own | +1 closed | none |

ALL without A2 (t_ALLnoA2; t_ALL with the held A2 gives the same total): 32,408 -> 32,417 (+9).
- 7 SPLIT_CLOSED, 2 CHANGED (F1), and 2 SPLIT_NARROWED. 0 NEW_SPLIT.
- Per batch: t_F1 32,410, t_A1 32,413, t_B1 32,409, t_C1 32,409; 0 NEW_SPLIT in each (tracker/out/trkdiff_*.txt).
- 00aab6e0 / 00ac1e90 change only in binding fields: the sandbox drops their ??_E slot lines, which grade_src pairs do not carry.
  derive reads both slot lines as same_witness self, so they reproduce.
- EXPECT was stated first (tracker/EXPECT_NF548_F1.txt, EXPECT_NF548_ALL.txt). Its total line mis-added +10. The itemized list gives +9,
  which is what was measured; the correction is appended there.
- Rows that do not close, and why: F548-5. Each keeps a stale or live stand-in line witnessed outside the run.

## Gates (evidence/ in each run dir)
- vland strict (LANDVERIFY_STRICT_HEADERS=1), HEAD -> new:
  - F1: definers HEADER_POLICY -> RELOCATION_MATCH PASS; emitters HEADER_POLICY both (not worse).
  - A1 / B1 / C1: MATCH or HEADER_POLICY -> MATCH PASS.
- Non-strict vland: PASS HEAD and new for all 15, on the HEAD tests (none edited).
- Leaf raw-equal 15/15 (objcmp). C1's is read at each object's own leaf (leafeq548: 17 / 17), because objcmp reads the HEAD object at the
  new leaf; its objcmp file carries a note. .drectve EQUAL 15/15.
- pk_all --leaf --addrs (new): no NEQ copy anywhere.
  - Every gained copy with a table address reads EQ (C1: the STLport list helpers at 0x0041C780 / 0x0041C7A0 / 0x0041C7C0 / 0x0042B677).
  - The others are NOADDR, leafref n / reach n: IsLetterBoxMode, CFadeInFadeOutBase::IsActive / IsOpening / IsClosing,
    Material GetName ?B, the list iterator helpers.
- The strict-debt rows (the F1 emitters) have clean pk_n.
- Vftables:
  - F1's four emitters: witness501s slots_obj + derive (ch / cn / cw) and slotchk546.
  - Slot 2 now names the definer's new self: STANDIN until landing, the same pair that the TABLE_CHANGES replace moves.
  - The seven row-local placeholder slots (v1, v3..v7, the base WriteToFile) read WRONG identically in HEAD and new: HEAD debt (R527-1),
    not added (RHP25-5).
  - No other row emits a vftable.
- Callee pairs: differential 0 in every run. Absolute: every pair tabled (callee_abs.tsv).
- Old-spelling census (compiled; 0 failures):
  - F1: work/cen_f1, 48 sources naming the two classes. Only the unit's eight objects (six rows plus two thin includers) emit the old ?AV
    spellings.
  - Item 1: work/cen_a / a2x / b / c, 37 + 15 + 18 + 9 sources naming the members, the helper classes and the stand-ins.
  - No table line binds any item-1 old self. The generic stand-in names (?IsSet@T@@, ?Get@T@@, ?DrawGetEnvironment@@) are still defined
    by other rows at their own addresses, with no table line.
- New-self census: no other landed object defines a new self, except ?IsScreenFullyFadedOut@CDisplayEngine@@QBE_NXZ (three pick-any
  copies; hence the A2 hold, F548-8) and the helpers named above, which are pick-any.
- Definer link (EXPECT stated before each control, evidence/link):
  - Unit: +0 in all four runs. F1 includes the two thin includers and 12 census definers. A1 / B1 / C1 include their census
    definers. C1 reruns with the landed rows whose selfs it gains pick-any (0x0041C780 / 0x0041C7A0 / 0x0041C7C0) and the size
    binding's row 0x0042B677: added by symbol 0 (link_unit2.txt).
  - Each planted control: +1, as stated.
- Layout:
  - F1: FIELD_MOVED = the row-local truncated base replaced by the real base chain. Name keeps its offset (+44 / +76) and sizeof
    stays 60 / 80 (LAYOUT_MANUAL.txt). The emitters change one member-function return type only.
  - Class-move rows: laymove548, SAME_OFFSET 13/13 (A1 / B1 rows + C1's OracleSymbols +64; every field the HEAD body reads = the
    header member the new body reads).
  - 009cbb80: Alignment +0x98 is header-asserted; HEAD read self + 152.
- name_gate:
  - F1 definers FAIL -> PASS; F1 emitters FAIL(7 / 9) like for like.
  - All item-1 rows FAIL -> PASS.
- Identity:
  - F1 definers: the new self = base1's rtti field (evidence/rtti_identity.tsv).
  - Item-1 rows: the new self = the table's existing PDB line from a landed caller, and each caller's compiled object references that
    spelling (U): 0x007B1A30, 0x00644677, 0x006E7290, 0x00832260, 0x0047E196 (compiled separately), 0x00B23B50, 0x00A39C70, 0x007E6750.
  - All moved rows are in the Ego_r + FableWin sets (pdb_sets egor,fablewin); the two narrowed rows have self == pdb_spelling.
  - No descriptive names.
- T3 / HOLDS / HEADER_QUEUE / claims / locks:
  - The HOLDS line for 00aa9ad0 / 00abfbf0 names this route (F544-13).
  - T3 line 3190 names 00647308 in its reason column only: T3_PULL, pull and restore.
  - No hash-keyed list names any row.
- Catalog: relabel.tsv (9 lines) and CATALOG.tsv. Applied first in the tracker runs.

## DEBT
- The HEAD tests of all 15 rows are self-contained (they model the old types and never link the row). They are kept (RHP30-2); every
  row passes vland new on them.
- F1 emitters: the row-local base keeps its placeholder slots (WRONG v retail names in HEAD and new). The model's debt stays (R522-7).

## Held
- 0x004A9210 (A2): probed clean in the pick-any form, but NF532-3 holds it (a landed NEQ pick-any copy of the name it would make a
  self). Moved to held_rows/A2; lock released; F548-8.

## Departures / process
- F1's two Option S thin rows are not in rows.txt: they have no source edit (F548-7).
  - Their new objects were built from probe copies that include the new owner text by absolute path (work/f1_probe); the census and the
    link use those copies.
- mkspec546.py was opened with a no-op `sed -i` (it matched and rewrote nothing), inside my folder.
- A first tracker run (t_F1) failed on a relative spec path and was cleared with clean.py before the rerun.
- Copies of tracker outputs that went into evidence/screen by mistake were cleared with clean.py.
- One command began with a no-op `sleep 0;` (a status read); no other sleep or wait was run.
- 0x00AAAA60 / 0x00AC0FC0 (F544-15 rows, touched for the slot respell only) also gained a `// Leaf:` line naming their unchanged
  self (base1 rec self_leaf). It is a comment, and the objects are identical apart from the slot symbol.
- F1 SELF_SYMBOLS carries each row's non-strict vland status (RELOCATION_MATCH), as NF544's U2 does; the strict verdict of the four
  emitters is HEADER_POLICY in both HEAD and new.
- Nothing was written outside my folder: no git, no rm. Every grade ran under timeout 900, one compile job at a time.
- Locks: the 15 run-dir rows, released at hand-back (LOCKS.txt); 0x004A9210 released when held.
  - orig/ was cmp-equal to the tree at release.
  - No row source or test changed in the tree since orig/.
  - At release a new LANDING_IN_PROGRESS marker existed (a landing started after my last base); no base or orig/ copy was taken
    under it, and the release-time compare above still read every row source, test and both thin includers cmp-equal.

## Stop rule
15 rows ported (>= 15). The half is not exhausted: F548-1 lists 49 table-bound class-move rows left (all in the post-move pool), and
F544-1..11 are untouched.
