# P4B_STL4: the C5 STLport port-class batch, plus the STL3 follow-on 0x008843F0 unit (18 tracker moves)

Under ruling R7, a port-class callee takes whatever its ported caller relocates to. Under C5-R1, each caller (the "binder") was first ported onto the **unmodified** `stlport/fable_map.h`:
- per-row opt-in defines;
- the row's own element types;
- the explicit member instantiation the row already had.

A probe TU compiled with the row's catalog flags decided each port:
- LEAFEQ of the binder's leaf against HEAD, with the AUTOMAP callee pairs;
- each changed callee checked to reach its R7 canonical spelling;
- a pk_all screen of every gained copy (0 gained NEQ for every kit row).

No `stlport/*` file changes.

The STL3 follow-on (C6-R1: "STL3 follow-ons fold into B's next kit on a tip containing STL3"; STL3 landed as 7728f31b50):
- the 0x008843F0 unit closes by widening its two remaining `_M_create_node` definers, 0x00884120 and 0x00884490, the same way STL3 widened 0x008843F0 / 0x008840D0;
- 0x006F5C10 is not in this kit (see "Not in this kit").

## Units (all LEAFEQ PASS in the lane and at the gate)
| binder / row | route | callee(s) moved to the R7 canonical | self |
|---|---|---|---|
| 0x00778280 map<long, CShopItem>::operator[] | header (INSERT_UNIQUE_HINT_BODY + ORIGINAL_INSERT_BODY + size inc / dec bodies) | insert_unique(hint) 0x00777BA0 | unchanged (two-PDB) |
| 0x009913D0 map<ulong, CFileObject*>::operator[] | header (same set) | 0x00991030 | unchanged (two-PDB) |
| 0x00B97B60 map<EEngineRenderLayer, CEngineSceneRenderStats>::operator[] | header | 0x00B97370 | unchanged (two-PDB) |
| 0x007EA1A0 map<CThing*, float>::operator[] | header | 0x007E9DE0 | full STLport spelling (its own split_unknown closes) |
| 0x009B7BC0 map<ulong, CDefPointer<CDefClassBase> >::operator[] | header | 0x009B6580 | full STLport spelling (split_unknown -> split_fixable: the census `??ACDefMap@@` stand-in remains) |
| 0x0076AFF0 map<EObjectAugmentationType, CObjectAugmentationSoundSet>::operator[] (V1+V3+V8) | header | 0x0076A700 | onto its two-PDB spelling |
| 0x009EFCF0 map<char, CCharString>::operator[] | header (FABLE_RETAIL_STLP_MAP + FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ: STLport's `__default_constructed`, as the row's notes require) | 0x009EF4D0 | onto its two-PDB spelling |
| 0x005B3076 map<CComponent*, CList*>::operator[] (V2) | header (FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE) | private `_M_lower_bound` 0x005B1DA0 | unchanged (FableWin) |
| 0x008259C0 set<u64>::_M_copy (self row) | header (TREE_MCOPY_BODY + SET) | - | onto the R7 canonical |
| 0x009AAEB0 set<CWideString>::insert_unique (self + binder) | header (MAP + SET + RB_GLOBAL_DECREMENT_SIZE_BODY) | `??F` 0x009AA3E0, `_M_insert` 0x009AA900 | onto the R7 canonical |
| 0x009AA900 set<CWideString>::_M_insert | header (MAP + SET + ORIGINAL_INSERT_BODY) | - | onto the STLport spelling its caller 0x009AAEB0 now relocates to (agree_std kept) |
| 0x009A7A20 CBankFileManager::GetAllRetailPaths | header (MAP + SET + TREE_INSERT_UNIQUE_DECL_ONLY, as the landed sibling 0x009A7D40); the row-local CBankFileManager model is kept (HEAD's, HDR_AS_HEAD) | insert_unique 0x009AAEB0 | onto its two-PDB spelling (agree_std -> agree_pdb; Ego_r `.\Release\lib_bank_file_manager.obj` + FableWin) |
| 0x008843F0 / 0x008840D0 (STL3 follow-on) | **widened** (STL3's measured texts: the header port is NEQ at 0x008840D0) | `_M_create_node` 0x008840D0 | R7 canonical / STLport spelling |
| 0x00884120 `_M_clone_node`, 0x00884490 `_M_copy` | **widened** (iterator traits + `class _Alloc = allocator<V>`) | `_M_clone_node` 0x00884120 (from 0x00884490) | STLport spelling; 0x00884490 onto the R7 canonical |
| 0x00884830 insert_unique(hint) | access letter: `_M_insert` private (Q -> A) | 0x008843F0 | unchanged |

Widened in place: the four rows of the 0x008843F0 tree instance. For each, the shared-header route was measured NEQ in STL3 (0x008840D0's `_M_create_node` expands `??0CBaseIntelligentPointer`). Their source notes say so.

## Per kind (C5 port class: 30 binder units attempted, 10 closed = 33 %, plus the STL3 follow-on unit; 0x005BB85A not opened)
The pilot's per-kind self-row rates (V1 8/13, V1+V8 4/4, V4 2/2) were INFERRED for these caller-side rows. Measured here:
- **V1:** 8 callee addresses closed of 15 attempted (0x00777BA0, 0x00991030, 0x00B97370, 0x007E9DE0, 0x009B6580, 0x009EF4D0, 0x008259C0, 0x009AA3E0 + 0x009AAEB0).
  - Failed: 0x0082F930 (binder 0x0082FB90), 0x0047C8C0, 0x009C2800, 0x009C29B0, 0x00AD5030 / 0x00BD8DC0 (gate 6b, below), 0x00990DC0 (tool limit), 0x005BB85A (not opened).
- **V1+V3+V8:** 1/1 (0x0076A700).
- **V2:** 1 of 4 (0x005B1DA0).
  - 0x005D84F2: gained NEQ map::insert.
  - 0x0082F0D0: with 0x0082FB90.
  - 0x009901D0: tool limit.
- **V4:** 0 of 2.
  - 0x008AFD00: binding not in the leaf.
  - 0x00516F80: CCharString key, parked.
- **V1+V3, V3, V3b, V1+V3b, V2+V5+V8, V1+V8:** 0 closed. Their bounds callees wait on R7b, or they go through list / vector / set members outside this route (T3 lines).
- **STL3 follow-on:** 0x008843F0 and 0x00884490 moved.
- **Parked, not attempted (C5-R1, CCharString key):** 0x004753D4, 0x00475453, 0x004759AD, 0x0047547D, 0x008AE1E0, 0x0042AE58, 0x0057FE4A, 0x00516AF0, 0x00516F80.
  - Unit failed in STL3: 0x00593CE4, 0x00813200.
  - V6, held on the R7b line: 0x006F0C70, 0x006F0CF0.

## Gates
`logs/gate_P4B_STL4.log` (run 2, at 34559f751c): **KIT_P4B_STL4_GATES_PASS**.
- Step 3: 16 deletes and 13 adds, 0 misses; multi-target 44 -> 44; self_symbols 1 added and 10 replaced.
- Step 3c: symbols at 2+ addresses 1021 -> 1021.
- Step 3d: 21 symbols leave the tables; 0 are a landed row's live self; 0 landed definers or referencers outside the kit (respell_batch definer_check: 16 deletes, 0 kept).
- Step 4: regrade 17 / 17 strict.
- Step 5: pk_all NEQ 0 (EQ 88, NOADDR 382); 5 NEQ copies that the owners' HEAD objects also have are unchanged; 0 bookings; 303 no-home copies listed (unbooked, unreached; NOHOME_gained.txt).
- Step 6: vtgate2 3 OK, unchanged.
- Step 6b: 0 clashes, 3 HEAD debt. New-self check: 11 new selves, 3 outside copies, all identical pick-any.
- Step 7c: OBJEQ_RENAME PASS for 0x00884830.
- Step 7d: LEAFEQ PASS for the other 16 rows.
- Step 7b: owner link rc=0, 0 LNK2005 / LNK1169, 0 gained.
- Step 8: moves 18, expected 18 (tracker dry run); no address gains a spelling outside EXPECTED_MOVES; 13 T3 lines.

Run 1 stopped at step 6b (new-self check). The new selves of 0x00AD6420 and 0x00BD9110 (their two-PDB / STLport operator[] spellings) are already defined as referenced pick-any copies by the landed caller units 0x00ACDB80 and 0x00BD2A90, comdat_cmp DIFFERENT. Both pairs were dropped to one T3 line (parents-first route), with no booking and no table workaround.

## Moves (EXPECTED_MOVES.tsv, from the tracker dry run): 18
- split_unknown -> agree_std: 14.
- split_fixable -> agree_pdb: 2 (0x0076AFF0, 0x009EFCF0).
- agree_std -> agree_pdb: 1 (0x009A7A20).
- split_unknown -> split_fixable: 1 (0x009B7BC0).

## Multi-target and links
Multi-target 44 -> 44. LNK2005 0 and LNK1169 0, counted apart. N1_TOOLS3 lines: NEQ 0, bookings 0, 303 listed no-home copies.

## T3
**Added (T3_ADD.tsv, 13 lines):**
- the R7b-dependent bounds group (0x0059AF83, 0x005F8992, 0x005F89B7, 0x00A614B0, 0x00AD5630: their ports pass, but the out-of-line `_M_lower_bound` relocates to the header's node-base return, where R7's canonical is `_Link_type`);
- 0x0082FB90's pair;
- 0x005D84F2;
- 0x00990DC0 / 0x009901D0 (tool limit: respell_batch's unchanged-self fallback proves leafeq with one callee pair only);
- 0x00B2F240;
- the two display-mode enumerators;
- 0x0047C8C0;
- the list / stack binders;
- 0x0070AFE0;
- 0x00614A10 / 0x0065914B;
- 0x005BB85A;
- 0x008AFD00;
- the 6b pair 0x00AD5030 / 0x00BD8DC0.

**To strike (coordinator):** the P4B_STL3 line "0x008843F0 0x008840D0 C5 self-row port (map<CThing*, CThingGraphicByPassFlagState>::_M_insert and its out-of-line _M_create_node)". This kit closes it.

## Not in this kit: 0x006F5C10 (STL3 follow-on 2)
Adding `FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY` to 0x006F5C10 needs no header edit. It was measured in the lane:
- leaf LEAFEQ PASS (8717 bytes);
- the parent's NEQ `_M_decrement` copy becomes EQ (pk_all 43 EQ / 1 NEQ -> 44 EQ / 0 NEQ).

The row is included by 30 landed rows (Option S thin rows). Step 1's include gate makes all 30 kit owners, each needing a hand LEAFEQ line, and respell_batch cannot prove an unchanged-self owner with 0 callee pairs. It goes in its own small truth-fix kit; it is not folded in here.

## Landing
- **Queue subject:** `land: P4B_STL4 C5 STLport port-class batch (10 port-class units onto stlport/fable_map.h) and the 0x008843F0 tree unit widened (18 moves)`
- **Body:** `Ports 10 C5 port-class units onto the unmodified stlport/fable_map.h so their callees take the R7 canonical spellings, widens the remaining 0x008843F0 tree definers 0x00884120 / 0x00884490, and gives 0x00884830 the private _M_insert letter; 18 tracker moves, 13 T3 lines (PLAN4 kit P4B_STL4).`
