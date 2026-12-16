# PLAN4 kit P4A_E1R1: eight RTTI deleting destructors become thin rows of the units that emit them

Staged and gated; nothing is landed. PLAN4 wave 1, item A3, agent A. The kit holds:
- the seven tier-2 rows (ranks 3 to 9) of the E1 ranking `$S/names14/e1_rank_final.tsv`;
- the CStartupDefinitionManager pair from N1_B2, folded in by coordinator ruling B2-R1.

Gate:
- Origin tip 5bb661c791 (N4_TOOLS3b applied); see `logs/GATED_AT.txt` and `logs/land_check.log`.
- The last line is `KIT_P4A_E1R1_GATES_PASS`.

**Tracker moves: 9.** EXPECTED_MOVES.tsv equals the tracker at step 8. The numbers come from a tracker dry run (`logs/TRACKER_DRY.txt`).

| address | from | to |
|---|---|---|
| 0x00433D19 | rtti_identified | agree_pdb |
| 0x004C2130 | rtti_identified | agree_pdb |
| 0x0062F6F0 | rtti_identified | agree_pdb |
| 0x006A08B0 | rtti_identified | agree_pdb |
| 0x0084AAC0 | rtti_identified | agree_pdb |
| 0x009D81A0 | rtti_identified | agree_pdb |
| 0x00A98910 | split_fixable | agree_pdb |
| 0x00A98980 | rtti_identified | agree_pdb |
| 0x00BACB80 | rtti_identified | agree_pdb |

| tracker moves | count |
|---|---:|
| per kit (P4A_E1R1) | 9 |

- No address gains a spelling.
- Each callee drops the stand-in spelling the thin row bound. 0x00A98910 thereby reaches agree_pdb.
- The other callees stay split, each one spelling fewer: 0x0099A2E0 18 -> 17, 0x005CC091 4 -> 3, 0x009D6490 4 -> 3, 0x0099A300 53 -> 52, 0x009B02E0 3 -> 2.

**Result: 8 picked, 8 passed, 0 failed, 0 unopened.**

| kind | rows | passed / failed / unopened |
|---|---|---|
| E1 thin row, parent unchanged (tier 2) | 7 | 7 / 0 / 0 |
| E1 thin row, parent edited (CStartup pair) | 1 row + 1 owner | 1 / 0 / 0 |

Gate runs:
- **Run 1** stopped at step 4 on paperwork. 0x00433693 failed strict headers: SHARED_HEADER_AVAILABLE for CDefinitionManager and CStartupDefinitionManager, the HEAD state. The row comment explains that engine/CStartupDefinitionManager.h is a flattened 0xF0 view that cannot emit a vtable store. The fix was an `HDR_AS_HEAD.txt` line for 00433693. The other 9 rows passed. (`logs/land_check_run1.log`)
- **Run 2** passed.

## Rows
Each of the eight rows becomes an Option S thin row of its emitter: `#include` of the emitter's source and no code of its own, built with the emitter's catalog flags. The rows came from the round 9 to 12 tools (`screen.py`, `maptgt.py`, `member13.py`, `e1_build.py`, `e1_stage.py`), copied to `$S/p4a/e1r1/tools`. No source is renamed. Tests are unchanged.

| E1 row | new self | emitter (parent) | callee map | vtgate2 |
|---|---|---|---|---|
| 0x004C2130 | `??_GC3DOrientationInterpolator@@UAEPAXI@Z` | 0x004BE4E0 | `?Dtor@C3DOrientationInterpolator@@QAEXXZ` -> `??1CBaseClass@@UAE@XZ` (0x0099A2E0) | OK |
| 0x0062F6F0 | `??_GCCombatActionBase@@UAEPAXI@Z` | 0x0062F3B0 | none | slot OK; parent BAD (VT_ACCEPT) |
| 0x006A08B0 | `??_GCCreatureAction_UnsheatheItemFromInventory@@UAEPAXI@Z` | 0x0069F0F0 | `?CCreatureAction_UnsheatheItemFromInventory_dtor@@...` -> `??1CCreatureAction_UnsheatheItemFromInventory@@UAE@XZ` (0x005CC091) | OK |
| 0x0084AAC0 | `??_GCCreatureAction_PlayAnimation@@UAEPAXI@Z` | 0x00843A80 | none | slot OK; parent BAD (VT_ACCEPT) |
| 0x009D81A0 | `??_GCBankFileAsync@@UAEPAXI@Z` | 0x009D6490 | `?Dtor@CBankFileAsync@@QAEXXZ` -> `??1CBankFileAsync@@UAE@XZ` | slot OK; parent BAD (VT_ACCEPT) |
| 0x00A98980 | `??_GCTemporaryBuffer@@UAEPAXI@Z` | 0x00A98910 | `?CTemporaryBuffer_dtor@@...` -> `??1CTemporaryBuffer@@UAE@XZ` | OK |
| 0x00BACB80 | `??_GCEngineScenePrimitiveStatsEnumerator@@UAEPAXI@Z` | 0x00BACA20 | `?CEngineScenePrimitiveStatsEnumerator_dtor@@...` -> `??1CBaseClassNonCopyable@@MAE@XZ` (0x0099A300) | OK |
| 0x00433D19 | `??_GCStartupDefinitionManager@@UAEPAXI@Z` | 0x00433693 (edited) | `?Dtor@CStartupDefinitionManager@@QAEXXZ` -> `??1CDefinitionManager@@UAE@XZ` (0x009B02E0) | slot OK; parent BAD, unchanged from HEAD (VT_ACCEPT) |

Evidence, per row:
- Retail RTTI puts the address in slot 0 of the class's vftable (`rebuild/manifest/rtti-vtables.tsv`). The body is scalar, so the kind is `??_G`.
- PDB spellings appear in each staged source: the `??_G` or the `??_E` alias in Ego_r, FableWin and Ego_d. Each row has two sets.
- Unit: Ego_r and FableWin both list the deleting destructor in the emitter's object (member13 `SAME`).
- Screen (`$S/p4a/e1r1/scr`): each parent's `??_G` is BYTES_EQ to the HEAD leaf, with 0 NEQ and 0 reached no-home copies.
- Map targets: every old callee spelling's target equals the new spelling's target in the parent or the table (`map_ok`).
- Hub targets: ranks 6 and 7 bind `??1CBaseClass@@UAE@XZ` (859 binders) and `??1CBaseClassNonCopyable@@MAE@XZ` (300 binders). Their map lines touch only the thin row's own binding. The table change is one stand-in delete each; no other row changes.

The CStartupDefinitionManager pair (ruling B2-R1):
- 0x00433693 (ctor, an edited owner) drops its `virtual ~CStartupDefinitionManager();` declaration, so the destructor is implicit.
  - Both PDBs' type records mark it `public virtual compiler-generated`. Ego_r has no proc for it.
  - Its `??_GCStartupDefinitionManager` then inlines the destructor and calls `??1CDefinitionManager@@UAE@XZ` directly. That is byte for byte retail 0x00433D19 (26 B, `pop ecx`): probe, then gate LEAFEQ.
  - The bare Leaf line is completed.
  - The row stays RELOCATION_MATCH. Its leaf is unchanged (LEAFEQ PASS, 29 B).
  - Its homeless reference to `??1CStartupDefinitionManager@@UAE@XZ` is gone.
- 0x00433D19 lists both PDBs' unit: Ego_r proc 10 / FableWin proc 4 in startup_definition_manager.obj, with the ctor.
- Parent debt: 0x00433693's object defines only its ctor, `??_7` and `??_G`. The `??_G` had no home at HEAD and gets one here. 6b: 0 clashes.

Other checks:
- **Includers:** no landed source or test includes any of the 9 files (case-insensitive grep). include_gate: 1 includer line, the thin row 0x00433D19's own include of 0x00433693, carried.
- **Pending overlap:** no pending kit (origin or `$S/p4b/kits`) names any row, owner or parent.

## Tables
- reloc_bindings: 14 lines (6 delete, 8 add), misses 0.
  - 8 adds: one `??_G` per row, witnessed by its parent.
  - 6 deletes: the stand-in callee spellings that only the HEAD rows bound, at 0x0099A2E0, 0x005CC091, 0x009D6490, 0x00A98910, 0x0099A300 and 0x009B02E0.
- Multi-target: 44 -> 44.
- self_symbols: 8 replaced. **Step 3c: 1,026 -> 1,026.**
- Oracle and manifest: 8 names become `` <Class>::`scalar deleting destructor' ``.
- HDR_AS_HEAD.txt: 00433693.

## Gates (`logs/land_check.log`)
- **1:** include_gate 0 not carried; 1e 0 gained warnings.
- **3d:** 14 symbols lose their last address; 0 landed objects define or reference them (3,041 candidates). 3b: 0 residual binders.
- **4:** 10 / 10 MATCH or RELOCATION_MATCH with PASS (strict headers and strict leaf; 00433693 is HDR_AS_HEAD).
- **5:** pk_all EQ 30, NOADDR 55, **NEQ 0**; debt copies changed 0.
  - No-home copies: 0 stopping, 54 listed (unbooked, unreached; `logs/NOHOME_gained.txt`). These are the parents' helper copies, as at HEAD.
- **6:** vtgate2, 9 objects: 5 OK, 4 as recorded in VT_ACCEPT.tsv.
  - The 4 are 0x0062F6F0, 0x0084AAC0, 0x009D81A0 and 0x00433D19. Each records its parent unit's own verdict; the thin row's slot 0 reads OK, bytes EQ (`logs/vt_*.expected`).
  - Owner 0x00433693's verdict is unchanged from HEAD.
- **6b:** strong-definition pre-check 0 clashes, 3 HEAD debt. New-self check: 8 new selves, 25 landed definers, 21 identical pick-any copies, 0 T3 pick-any debt.
  - **OUTSIDE lines (N4_TOOLS3b, listed, not stops; `logs/OUTSIDE_COPIES.txt`):** 4 pre-existing DIFFERENT copies of `??_GC3DOrientationInterpolator@@UAEPAXI@Z`, in 0x004C3D30, 0x00550940, 0x00BD6B90 and 0x00BD6DF0. Each is reached by alias, and its include closure holds no kit file, so the copy is HEAD's. They get one T3_ADD line (below).
- **7d:** LEAFEQ PASS 9 / 9.
- **7b owner link:** LNK2005 0, LNK1169 0 (HEAD side also 0); gained 0.
- **8:** moves 9 == expected 9; 0 addresses gain a spelling.
- **N1_TOOLS3 lines:** NEQ 0; bookings 0; reached no-home copies stopping 0; listed 54; 3d uncleared 0.
- **Rows at or above 0x00840000:** 4 / 8.

## T3
**Strike (coordinator):** `N1_E1A 0x00433D19 "thin-row callee self first: identity"`. 0x00433D19 is now a thin row of 0x00433693 and binds `??1CDefinitionManager@@UAE@XZ` at 0x009B02E0. The table already had that line, with witness 0x00CD4330.

**Fixed:** no other T3 line names a row, owner or parent address of this kit.

**Added** (T3_ADD.tsv, 2 lines):
1. `p4a_e1r1 0x00450BFF 0x00450BE3 0x009B02E0 0x009B9270`, "unit shape: the CGameDefinitionManager ctor unit 0x0044C6C2" (ruling B2-R1's FAIL branch). Measured:
   - A user-written virtual ~CGameDefinitionManager compiles to 121 B with a vptr store, against retail's 115 B with none.
   - With the destructor implicit, the ctor unit emits `??1CGameDefinitionManager@@UAE@XZ` byte for byte retail 0x00450BFF. Its `??_GCGameDefinitionManager` keeps a frame (`push ebp / mov ebp,esp`) that retail 0x00450BE3 lacks, even with `optimize("y",on)` restored straight after the ctor.
   - Exit: read both PDBs' type records for ~CGameDefinitionManager first.
2. `p4a_e1r1 0x004C2130`, "pick-any debt (copy)": the 4 OUTSIDE copies above.

## Landing block
Queue subject: `land: eight RTTI deleting destructors become thin rows of the units that emit them, and ~CStartupDefinitionManager is implicit as both PDBs record (PLAN4 kit P4A_E1R1)`

Body:
> 0x004C2130, 0x0062F6F0, 0x006A08B0, 0x0084AAC0, 0x009D81A0, 0x00A98980 and 0x00BACB80 take their RTTI deleting-destructor names
> (two PDB name sets each) as Option S thin rows of the landed units that store their vftables and emit them byte-equal. Their stand-in
> callee spellings leave the table. 0x00433693's ~CStartupDefinitionManager becomes implicit (both PDBs: compiler-generated), so its
> deleting destructor calls ~CDefinitionManager directly, as retail 0x00433D19 does. 0x00433D19 becomes its thin row. Tracker: 9 moves
> to agree_pdb.
