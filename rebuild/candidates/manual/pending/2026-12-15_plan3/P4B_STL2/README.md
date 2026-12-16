# P4B_STL2: the first C6 vector pass (10 `_M_clear` self ports) plus the 0x00991350 two-callee binder, 12 tracker moves

PLAN4 rulings C6-R1, C6-R2, C5-R1, R7 and STL-R2 item 3. Built with respell_batch (`logs/STL2.tsv`, `logs/build.log`) and gated at 75ea730404: `KIT_P4B_STL2_GATES_PASS`.

## Rows

**C6: 10 self rows, each a stand-in vector model ported onto the unmodified shared `stlport/fable_containers.h`.**
- Each row becomes one explicit instantiation, `template void std::vector<T >::_M_clear();`, of STLport 4.6.2's protected `_M_clear`.
- The element type T comes from the callers; the self is the census canonical spelling.
- No header edit (C6-R1).
- Where an element type has a shared header, the row includes it instead of declaring a local enum.
- The `CArenaCreatureDef`, `CArenaWaveDef` and `CHeroSoulsCreatureDef` rows define `FABLE_RETAIL_DEF_CLASS_BASE` before the include. That is the header's existing guard; no edit.

| row | was (stand-in self) | new self (`?_M_clear@?$vector@...@std@@IAEXXZ`) |
|---|---|---|
| 0x0045BCE4 | `?CActiveFile_OnReadFinished@@YIXPAUCActiveFile@@@Z` | `vector<unsigned long>` |
| 0x0045C75B | `?OnReadFinished_0045c75b@@YIXPAUCActiveFile@@@Z` | `vector<ECreatureGeneratorGenerateType>` (engine/CCreatureGenerationFamilyDef.h) |
| 0x00461EAF | `?OnReadFinished_461eaf@@YIXPAUCActiveFile@@@Z` | `vector<EActionRegisteredType>` (engine/EActionRegisteredType.h) |
| 0x00462595 | `?CActiveFile_OnReadFinished@@YIXPAUCActiveFile@@@Z` | `vector<EWeaponClass>` (engine/EWeaponClass.h) |
| 0x00462F42 | `?OnReadFinished_00462f42@@YIXPAUCActiveFile@@@Z` | `vector<bool>` |
| 0x00471F52 | `?CActiveFile_OnReadFinished@@YIXPAUCActiveFile@@@Z` | `vector<EOpinionAttitudeType>` (engine/EOpinionAttitudeType.h) |
| 0x0076B1A0 | `??1CRetailVector_SPairCMember_0099eae020@@QAE@XZ` | `vector<ParticleAndEndPoints>` |
| 0x00F26110 | `??1CRetailVector_poly0x38@@QAE@XZ` | `vector<CArenaCreatureDef>` |
| 0x00F26AA0 | `??1CRetailVector_poly0x3c@@QAE@XZ` | `vector<CArenaWaveDef>` |
| 0x00F273B0 | `??1CRetailVector_poly0x34@@QAE@XZ` | `vector<CHeroSoulsCreatureDef>` |

- **Tests.** The six `OnReadFinished` tests called the stand-in symbol. Each is now a standalone behaviour model of `_M_clear` for an element with no destructor: the block is freed once when start is non-null, nothing otherwise. That is the form of the landed `_M_clear` rows' tests (0x00568A90). Each test still prints its catalog PassPattern. The other four tests were already standalone.
- **Names.** ORACLE_EDITS gives the 9 oracle names that were still stand-ins the `std::vector<T, std::allocator<T>>::_M_clear` form of the landed rows (0x00568A90, 0x006FBE60). 0x00462F42 already had it. CATALOG_EDITS sets Module `std::vector` on the 10 rows (was `_global` / the `CRetailVector_*` stand-ins). This clears the strict-leaf STANDIN_LEAF warnings.

**0x00991350, `map<CThreadedFileManager::CPendingObjectSortKey, CFileObject*>::operator[]` (self unchanged).**
- The row-local STLport model and its same-TU noinline `insert_unique` stand-in are replaced by the unmodified shared `stlport/fable_map.h`, defset C of the STL4 lane: `FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE`, `..._INSERT_UNIQUE_HINT_BODY`, `..._MAP_ORIGINAL_INSERT_BODY`, `..._RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27`, `..._RB_GLOBAL_DECREMENT_SIZE_BODY`, `FABLE_RETAIL_STLP_MAP`.
- Its two callees take the header's spelling (R7 port class):
  - 0x009901D0 `_M_lower_bound` goes from public const to private const (QBE -> ABE). ABE is the spelling 0x00990CD0 already binds there; the return stays node-base, as R7e leaves it until the bound-return fix kit.
  - 0x00990DC0 `insert_unique(iterator, const value_type&)` now spells `_Rb_tree_iterator<V, _Nonconst_traits<V> >`.
- **Proof:** the self's COMDAT is compared under both callee pairs, with two LEAFEQ.tsv lines (gate step 7d reads each).
- respell_batch's composer takes one callee pair for an unchanged-self binder (`len(calls) == 1`). It was run from a lane copy that accepts two; the 2-line diff is in `logs/respell_batch_lane_copy.diff`. No tools change ships; the gate checks the lines itself (STL-R2 item 3).

## Gate (75ea730404)
- **Step 1:** include gate 0 includer lines; header policy 0 gained warnings; catalog edits 10, oracle edits 9.
- **Step 3:** table 2 deletes + 1 add, 0 misses. Multi-target 44 -> 44, none new. self_symbols: 10 replaced; symbols at 2+ addresses 1021 -> 1019.
- **Step 3d:** 6 symbols lose their last address, and 0 landed objects define or reference any of them (orphan census, 25,806 objects). Residual binders 0.
- **Step 4:** strict regrade 11 / 11 MATCH or RELOCATION_MATCH with PASS (strict headers and strict leaf).
- **Step 5 (N1_TOOLS3 lines):** pk_all EQ 10, NOADDR 91, NEQ 0, NEQ_AMBIG 0, debt copies changed 0. No-home pick-any copies gained: 0 stopping, 87 listed (unbooked, unreached). Bookings: none.
- **Step 6:** vtgate2 has 0 objects with a vftable.
- **Step 6b:** 10 new selves. 41 landed outside objects define 9 of them, all 41 identical pick-any copies; 0 clashes, 0 T3 debt.
- **Step 7d:** 12 LEAFEQ PASS: 10 selves, plus 0x00991350 with its 2 callee pairs.
- **Step 7b:** owner link rc=0, LNK2005 / LNK1169 0. HEAD's 3 lines are not gained (LNK2005 gained 0; nothing LNK1169).
- **Step 8:** moves 12, expected 12; 0 addresses gain a spelling outside EXPECTED_MOVES.

## Tracker moves (EXPECTED_MOVES = the tracker check): 12, all split_unknown -> agree_std
- The 10 C6 selves.
- 0x009901D0 and 0x00990DC0, the 0x00991350 callees.

## C6 pilot count (C6-R2)
The C6 `_M_clear` self pool is 47 rows, not 40: 29 drafted plus 18 undrafted (nested or template element types).

Of the 29 drafted:
- **Passed (this kit): 10** -> 34 % of drafted, over the 30 % threshold.
- **LEAFEQ fail: 2.** 0x004786AC, 0x008ACA50.
- **No self emitted: 7.** 0x00478A02, 0x004EB80E, 0x00CD325F, 0x0046F191, 0x0046F68C, 0x004773CE, 0x00478469.
- **Compile fail: 10.** 0x0046EE0A, 0x00471DF4, 0x0067B7E0, 0x00CD3D0B, 0x00D34E80, 0x00E54C10, 0x00F25AC0, 0x00F26D70, 0x00F2D1C0, 0x00440A70.

The failures and the non-emitters follow in B's next C6 kit, under C6-R2: one fix attempt per error cause, and the 7 non-emitters take one T3 class line naming the emitting row. The 18 undrafted are unopened.

Per kind: C6 self `_M_clear` 10 passed / 19 failed or held / 18 unopened; C5 two-callee binder 1 / 0 / 0.

## T3
- **Lines added:** none.
- **Line this kit settles** (coordinator strike): P4B_STL4's `0x00990DC0 0x009901D0 (binder 0x00991350)` line (T3_PORT_QUEUE about line 3253).
- **Left as is:** nf374's 0x00991350 line is about binder 0x0098F0F0's stand-in class, not this row.

## Landing
- **Queue subject:** `land: P4B_STL2 ten C6 vector _M_clear self rows onto stlport/fable_containers.h and the 0x00991350 two-callee map binder (12 moves)`
- **Body:** `PLAN4 C6-R2: 10 stand-in vector models become explicit STLport _M_clear instantiations (LEAFEQ, 0 gained NEQ), names and modules respelt; 0x00991350 ports onto fable_map.h with two LEAFEQ callee lines (STL-R2 item 3). Gate 75ea730404 PASS, 12 tracker moves.`
