# P4B_STL3: the C5 STLport self-row port pilot (PLAN4 ruling C5-R1), plus the GScratchBuffer atexit thunk, 19 tracker moves

Each pilot row's self spelling of an STLport `_Rb_tree` member moves to the canonical spelling. Under R7, canonical is what VC7.1 emits from the repo's stlport headers.

Per C5-R1, each row was first ported onto the **unmodified** `stlport/fable_map.h`: per-row opt-in defines, the row's own element types, and one explicit member instantiation. A probe TU, compiled with the row's catalog flags, decided the bytes.
- Proof against HEAD's object is LEAFEQ (the leaf COMDAT plus at most two callee pairs), plus a pk_all screen of every gained copy.
- Only where the header port measured NEQ is the row-local model widened in place to STLport 4.6.2's spelling. Each such row says so in its source.

No `stlport/*` file changes. GScratchBuffer's thunk rides along now that its parent landed in P4B_EP9 (641c2ebe6e).

## The list and the count (the reconciliation the coordinator asked for)
The brief's 26 is R7's four "easy" self-row groups:
- V1 (15), V1+V2 (5), V1+V8 (4) and V4 (2);
- that includes the CCharString-keyed 0x008AE380 and the four K6O rows (0x004754C6, 0x007AE1D0, 0x009AB2F0, 0x009D40B0).

The 27th address is **0x00781670**: a V5 row that round 5 moved out of STL1's 29 into this pilot (probe5b; its comparator is `CCompareDefString<long>`, not `less<CDefString>`).
- 27 = 26 + 0x00781670.
- Parked by R7 / C5-R1 and reported apart: the 4 K6O rows and 0x008AE380 (one T3 line).
- Unopened: **0x00B2F130**. Its callee `_M_insert` 0x00B2F060 is an R7 identity address (T3 line).
- **Rows attempted: 21. Threshold (40 %): 9 EQ.**

## Result per row (rows attempted 21: 15 landed EQ = 71 %, 6 not closed)
| row | member | route | measured |
|---|---|---|---|
| 0x0082F150 | set<u64> `_M_insert` | header (ORIGINAL_INSERT_BODY) | LEAFEQ PASS |
| 0x0082F7B0 | map<u64, CThingPosAndOrientation> `_M_insert` | header | LEAFEQ PASS |
| 0x004C4890 | map<void*, CRGBColour> `_M_insert` | header | LEAFEQ PASS; reached `_M_create_node` copy graded EQ at 0x004C41D0 |
| 0x00A2C4E0 | map<ulong, CCountedPointer<C3DAnimation2>> `_M_insert` | header | LEAFEQ PASS |
| 0x004C6960 | map<void*, CBulletTimeInfo> `_M_insert` | header | LEAFEQ PASS |
| 0x00616F90 | map<long, pair<long,long>> `_M_insert` | header | LEAFEQ PASS; 4 outside copies comdat_cmp IDENTICAL (6b) |
| 0x00AD54B0 | multimap<float, CCountedPointer<..>> `insert_equal` | header (STLP_MAP + INSERT_EQUAL_BODY) | LEAFEQ PASS with the callee pair `_M_insert` 0x00AD4540 (V8 class key `V?$pair` -> `U?$pair`) |
| 0x006C8350 | map<long, COpinionDeed*> `equal_range` (V4 fake scope) | header (BOUNDS_OUTOFLINE + BOUNDS_BODY_PASS22) | LEAFEQ PASS |
| 0x005289C0 | map<u64, pair<CCharString,CWideString>> `_M_create_node` (V4 fake scope `CNPCNameMapTree`) | header | LEAFEQ PASS |
| 0x00579D18 / 0x00579D55 | map<EHeroTrainableStatType / EHeroAbility, SExpSpendUndo> `erase(iterator)` | header (TREE_ERASE + ERASE_BODY) | LEAFEQ PASS |
| 0x00781670 | map<CDefString, long, CCompareDefString<long>> const member-template `find` | header (CONSTFIND_TEMPLATE_NOINLINE) | LEAFEQ PASS |
| 0x0042C058 | map<CComponent*, CComponent*> `equal_range` | header (BOUNDS_OUTOFLINE) | LEAFEQ PASS with callee pairs `_M_lower_bound` 0x0042AE90 / `_M_upper_bound` 0x0042AEB5 `QBE` -> `ABE` |
| 0x00813580 | map<u64, CGroupMemberData> `_M_insert` | **widened** | header NEQ: `_M_create_node` stays an out-of-line call where retail expands malloc and the pair copy. Widened: iterator traits plus the fifth parameter `class _Alloc = allocator<V>`. LEAFEQ PASS |
| 0x00A61360 | map<CWideString, CEntry> `insert_unique` | **widened** | header port LEAFEQ PASS, but it gains a pick-any `_Rb_global<bool>::_M_decrement` that pk_all grades NEQ against 0x004294E2 (the /O2 body). Widened: iterator traits plus `pair`'s struct key. LEAFEQ PASS with callee pairs `??F` 0x00A60890 and `_M_insert` 0x00A61270 |
| 0x0047C500 | map<ECategory, vector<CHeroLogBookEntry>> `_M_insert` | not closed (T3) | header port LEAFEQ PASS, but it gains a reached vector copy-ctor copy graded NEQ at 0x0047BB90. Widening needs a 2 -> 5 parameter tree and a vector allocator |
| 0x00593D76 | map<CDateAndTime, CWideString> `insert_unique` | not closed (T3) | header port gains NEQ copies (`_M_decrement`, `operator==`). The callee unit 0x00593CE4 gains 3 more. Both rows model a 3-parameter tree under optimize("y", off) / ("s", on) |
| 0x00813530 | map<u64, CGroupMemberData> `equal_range` | not closed (T3, V6) | header NEQ (no lower-out-of-line / upper-expanded shape). The widened model spells callee 0x00813200 with the node-base return, where its canonical is `_Link_type` |
| 0x006F2760 / 0x006F27B0 | map<u64, ..> `equal_range` | not closed (T3, V6) | header NEQ; widened LEAFEQ PASS. Gate run 2, step 6b: the caller units 0x006F3200 / 0x006F50B0 emit the same canonical equal_range as a referenced pick-any copy that is comdat_cmp DIFFERENT (callee `_M_lower_bound` return spelling) |
| 0x008843F0 | map<CThing*, CThingGraphicByPassFlagState> `_M_insert` | not closed (T3) | widened LEAFEQ PASS; its callee 0x008840D0 widened PASS, and the binder 0x00884830 takes the access letter. Gate run 1, step 3d: 0x00884120 / 0x00884490 still define the old `_M_create_node` spelling, so it cannot leave the table |

- Port-class row in the unit: **0x0042AEB5** `_M_upper_bound` takes the private access letter (`QBE` -> `ABE`), as its sibling self 0x0042AE90 is already spelt. Without it the dry run moved 0x0042AEB5 agree_std -> split_unknown, because its own self kept `QBE`. It has no tracker move.
- Per kind (pilot rows):
  - V1: 8 passed (7 header, 1 widened: 0x00813580), 5 failed (0x0047C500, 0x00593D76, 0x00813530, 0x006F2760, 0x006F27B0), 1 unopened (0x00B2F130), 1 parked (0x008AE380);
  - V1+V2: 1 failed (0x008843F0), 4 parked (K6O);
  - V1+V8: 4 passed (0x004C6960, 0x00616F90, 0x00AD54B0; 0x00A61360 widened);
  - V4: 2 passed (0x005289C0, 0x006C8350);
  - V5: 1 passed (0x00781670).
- Widened in place: 0x00813580 and 0x00A61360, each with the header port measured NEQ first (the probe header texts are in the lane, `p4b/stl3/hdr/`).

## GScratchBuffer atexit thunk (0x0122A9F0, datum 0x013CB498, initializer 0x01224270)
- **Thin row:** an Option S thin row of 0x01224270 (`#include`s it; Leaf `_$E2`). It closes through a DATUM_WITNESSES line to `?GScratchBuffer@@3VCScratchBuffer@@A`.
- **Oracle name:** the two-PDB proc name `` `dynamic atexit destructor for 'GScratchBuffer'' ``: Ego_r `.\Release\lib_global_data.obj` proc 6, FableWin `.\Debug\lib_global_data.obj` proc 10.
- **Why now:** the parent landed in P4B_EP9, so step 6b classes the ctor copy as "the landed parent unit carries it". In EP9's gate run 3 it was a CLASH, because the parent was a kit row.
- **Agent A's 0x009F4A00 fix:** no file is shared. This kit touches only the thunk row and its test.

## Table changes (respell_batch, step 3d: 0 landed definers)
- **Deleted (no binder left):** the old spellings at 0x00A60890 (`??F`), 0x00AD4540 / 0x00A61270 (`_M_insert` with `V?$pair`) and 0x0042AEB5 (`QBE` `_M_upper_bound`).
- **Added:** the private `ABE` `_M_lower_bound` / `_M_upper_bound` at 0x0042AE90 / 0x0042AEB5. At 0x0042AE90 the `QBE` line stays: binder 0x005B3167 still spells it, and its port waits on R7's port-class pass.

## Gates
`logs/gate_P4B_STL3.log` (run 4, at 492f3f53e8): **KIT_P4B_STL3_GATES_PASS**.
- Step 3: 4 deletes and 2 adds, 0 misses; multi-target 44 -> 44; self_symbols 4 added and 12 replaced.
- Step 3c: symbols at 2+ addresses 1021 -> 1021.
- Step 3d: 16 symbols leave, 0 landed definers or referencers.
- Step 4: regrade 17 / 17 strict. Step 4w: 1 datum witness added.
- Step 5: pk_all NEQ 0 (EQ 20, NOADDR 164); 0 bookings; 120 no-home copies listed (unbooked, unreached; NOHOME_gained.txt).
- Step 6: vtgate2 1 OK, unchanged.
- Step 6b: 0 clashes. New-self check: 16 new selves, 10 outside copies, all comdat_cmp IDENTICAL.
- Step 7c: OBJEQ_RENAME PASS for 0x0042AEB5 / 0x00579D18 / 0x00579D55.
- Step 7d: LEAFEQ PASS for the other 14 rows, 0x0122A9F0 included.
- Step 7b: owner link rc=0, 0 LNK2005 / LNK1169, 0 gained.
- Step 8: moves 19, expected 19; no address gains a spelling outside EXPECTED_MOVES; 9 T3 lines.
- Earlier runs, each stop dropping its rows to T3 (no booking, no table workaround):
  - run 1: step 3d orphan, 0x008843F0;
  - run 2: step 6b, 0x006F2760 / 0x006F27B0;
  - run 3: step 7c, the thunk's LEAFEQ.tsv line was missing from the composed kit; fixed by composition.
- N1_TOOLS3 lines: NEQ 0, bookings 0, listed copies 120.
- LNK2005: none.

## Tracker moves (EXPECTED_MOVES = the respell_batch tracker check (18) + the thunk (1) = gate step 8): 19
15 pilot rows; the callee addresses 0x00A60890, 0x00A61270, 0x00AD4540 (split_unknown -> agree_std: the last non-canonical binder spelling leaves); and the thunk 0x0122A9F0.

## T3
- Fixed: none (no T3_PORT_QUEUE line names a row of this kit).
- Added (T3_ADD.tsv): 0x0047C500; 0x00593D76 / 0x00593CE4; 0x00813530; 0x006F2760 / 0x006F27B0; 0x008843F0 / 0x008840D0; 0x00B2F130 (unopened); the 5 parked rows.
- Also added: the optional 0x004CA390 / 0x004CAA00 local-helper line, and agent A's 0x006F5C10 `_Rb_global<bool>::_M_decrement` item. That item does not fit this pilot: it is a different family, with a candidate scaffolding opt-in route.
- The owed GGame line is moot: GGame landed in P4B_EP9.

## Landing
- **Queue subject:** `land: P4B_STL3 C5 STLport self-row port pilot (15 rows onto stlport/fable_map.h or a widened model) and the GScratchBuffer atexit thunk (19 moves)`
- **Body:** `C5-R1 pilot: 21 rows attempted, 15 EQ (13 ported onto the unmodified stlport/fable_map.h, 2 row-local models widened where the header port measured NEQ), 6 to T3 with measured causes; the port-class self 0x0042AEB5 takes the private access letter; the GScratchBuffer thunk 0x0122A9F0 becomes the thin row of its landed initializer. No stlport header change.`
