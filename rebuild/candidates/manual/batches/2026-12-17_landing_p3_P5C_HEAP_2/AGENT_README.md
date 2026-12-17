# P5C_HEAP_2: the CDynamicObjectHeap rows move onto engine/CDynamicObjectHeap.h, two stand-in destructors take their template names, and the three LOCAL_HEAP atexit destructors become Option S thin rows (agent C, PLAN5 round 6), 9 tracker moves

- Queue subject: `land: P5C_HEAP_2, CDynamicObjectHeap ctor / dtor rows onto the engine header and the LOCAL_HEAP atexit thunks as _$E2 thin rows, 7 rows, 9 tracker moves`
- Body: `PLAN5 lane C round 6, brief item 1 (coordinator ruling on ??_G / ??_E) plus pilot PILOT_HEAP2. The constructors 0x00AF8700 / 0x00AF8B40 drop their row-local class copies for engine/CDynamicObjectHeap.h (leaf equality); the @DtorInputProcessManager@8 stand-ins 0x00AF8C50 / 0x00B495F0 become the out-of-line template destructors ??1?$CDynamicObjectHeap<116,529> / <72,16> as 0x00AF89F0 is (leafeq with two callee pairs each); the atexit thunks 0x0122AC70 / AC90 / ACB0 include their initializers' TUs and take _$E2. Four no-home bookings put each heap's ??_G at its scalar-only home. One stale reloc_bindings line (??_7CDynamicObjectHeap_116_529@@6B@ at 0x0129F650) deleted. Gated at 2754b8e4b9: 9 moves = expected.`

## What changes

| row | was | now | proof |
|---|---|---|---|
| 0x00AF8700 `CDynamicObjectHeap<24,853>::CDynamicObjectHeap(bool)` | row-local copies of CDynamicObjectHeapBase / CDynamicObjectHeap, out-of-line destructor | `engine/CDynamicObjectHeap.h` with FABLE_RETAIL_CDYNAMICOBJECTHEAP_DTOR_INLINE (retail's inline destructor); the constructor defined out of line in the row | leafeq (same leaf) |
| 0x00AF8B40 `CDynamicObjectHeap<116,529>::CDynamicObjectHeap(bool)` | the same | the same | leafeq (same leaf) |
| 0x00AF8C50 | `@DtorInputProcessManager@8` on a made-up CInputProcessManager | `??1?$CDynamicObjectHeap@$0HE@$0CBB@@@UAE@XZ`: `template CDynamicObjectHeap<116, 529>::~CDynamicObjectHeap();` | leafeq, map vftable 0x0129F650 and Release 0x00AF8BC0 |
| 0x00B495F0 | `@DtorInputProcessManager@8` | `??1?$CDynamicObjectHeap@$0EI@$0BA@@@UAE@XZ` (FableWin) | leafeq, map vftable 0x012A20F0 and Release 0x00B48D40 |
| 0x0122AC70 / 0x0122AC90 / 0x0122ACB0 | `?ClearCachedDefs@@YIXXZ` stand-in bodies | Option S thin rows: `#include` of the initializer rows 0x012244F0 / 0x01224540 / 0x01224590, leaf `_$E2` (Ego_r + FableWin `dynamic atexit destructor for 'LOCAL_HEAP_<Class>'`) | leafeq; OPTION_S.tsv |

- **DECISIONS.tsv** (decisions_check `--pending --rows`: all pass): the <72,16> names are PDB (FableWin / Ego_r / Ego_d); the <116,529> names take basis `rtti` (vftable 0x0129F650 RTTI `.?AV?$CDynamicObjectHeap@$0HE@$0CBB@@@`; TLC's decal heap arguments are in no PDB build, Ego_d's is `<132,465>`); `_$E2` takes basis `compiler`.
- **NOHOME_BOOK.tsv:** the four `??_G?$CDynamicObjectHeap@...` copies booked `addr:` at their scalar-only homes 0x00AF8A40 / 0x00AF8A70 / 0x00AF8CA0 / 0x00B496E0 (the N1_E1FIX precedent). Every object that stores a heap vftable reaches its ??_G through slot 0, and those homes have no self_symbols line, so without the booking gate step 5 stops (the round-3 failure of these thin rows). Each graded NOHOME_EQ in a pre-check (pk_all with the bookings).
- **SELF_MULTI_OK.tsv:** `_$E2` at the three thin rows (a per-TU compiler name, as the 15 `_$E2` selves at HEAD).
- **TABLE_CHANGES:** 5 deletes (the two `g_vtbl_CInputProcessManager_*` and two `MemberDtor_686df0_*` spellings, and the stale `??_7CDynamicObjectHeap_116_529@@6B@` at 0x0129F650, which the lane census of 0x00AF8B40 at HEAD shows is no longer bound: that row already emits the template vftable), 2 adds (the two `??1` selves).
- **Built with:** `respell_batch.py prep` / `build` (lane `heap2/build.sh`, cache mirror with lane census entries for 0x0122AC70 / 0x0122ACB0 / 0x00AF8700 / 0x00AF8B40). The tool proved 5 rows; it does not take rows with no rename, so 0x00AF8700 / 0x00AF8B40 were added by hand as owners (OWNERS.tsv, FILES.tsv, LEAFEQ.tsv identity lines). The TABLE delete, NOHOME_BOOK.tsv and SELF_MULTI_OK.tsv were also added by hand. Tests unchanged except 0x00AF8B40's, which links the row object and moves onto the header with it (the members read at their PDB offsets; Release defined as a counting stub).

## Findings
- **??_E is VC7.1's alias, not a model defect** (coordinator ruling 2026-12-17). Every object that emits a CDynamicObjectHeap<N,M> vftable has its slot-0 relocation on `??_E...` as a weak external whose default is the `??_G...` the same object defines. This holds for the home 0x00AF8A40 itself, for 0x00AF8700 as landed, for 0x00AF8700 on the header with the inline destructor, and for 0x00AF89F0. So the reloc_bindings line `??_E?$CDynamicObjectHeap@$0BI@$0DFF@@@UAEPAXI@Z 00af8a40 00af8700` stays, and moving the constructors onto the header does not change it (it is done for the shared-header rule). What blocked the thin rows was the missing address of `??_G` (no self_symbols line for the homes), which the bookings supply.
- The tracker classes the three `_$E2` thin rows `standin` (split_unknown -> standin), as it did the P5C_EP_1 thin rows. 0x00AF8BC0 / 0x00AF8C50 go to agree_unverified (the <116,529> spellings are in no PDB name set).

## Tracker moves: 9 (EXPECTED_MOVES = dry run)
- 0x0129F650, 0x012A20F0: split_fixable -> agree_pdb (B9 / B7 vftables);
- 0x00B48D40: split_fixable -> agree_pdb; 0x00AF8BC0: split_unknown -> agree_unverified (Release binders);
- 0x00B495F0: standin -> agree_pdb; 0x00AF8C50: standin -> agree_unverified (PILOT_HEAP2);
- 0x0122AC70 / 0x0122AC90 / 0x0122ACB0: split_unknown -> standin (`_$E2`).

No record moves backward.

## Gate
Gated at 2754b8e4b9 (second gate; the first stopped at step 4: the 0x00AF8B40 test linked the new object without a Release, fixed by moving the test onto the header): **KIT_P5C_HEAP_2_GATES_PASS**. The log is `logs/land_check.log`: regrade 7/7, leaf equality 7/7, no-home copies 4 booked EQ (0x00AF8700 / 0x00AF8B40 / 0x00AF8C50 / 0x00B495F0) and 3 listed (the thin rows' unreached ??0 copies), pk NEQ 0, moves 9 = expected 9.
