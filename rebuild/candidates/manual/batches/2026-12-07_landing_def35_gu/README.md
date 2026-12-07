# Landing DEF35 (2026-12-07): gu (CTCInventoryExperience::GlobalUpdate) and rulings R35-1 to R35-3

| record | rows | kind |
|---|---|---|
| this (gu) | 0x0056FC5D `?GlobalUpdate@CTCInventoryExperience@@QAEX_N@Z` (row-local, non-virtual) -> `?GlobalUpdate@CTCInventoryExperience@@UAEX_N@Z` (Ego_r + FableWin, the slot-26 override) on engine/CTCInventoryExperience.h (opt-ins `_GLOBALUPDATE`, add-only virtual declaration, and `_SPENDEVENT`, Ego_r's ExperienceSpendEvent typed under `#ifdef` with the old byte arrays as `#else`); deletes the made-up `??1CPickupList@@QAE@XZ` line at 0x0053C965 (the inline ~CListState) | port |

## Rulings
1. **R35-1, option (a):** 0x0050FA40 is renamed to `??0?$_Vector_base@JV?$allocator@J@std@@@std@@QAE@IABV?$allocator@J@1@@Z`.
   - The PDBs are Dinkumware builds, so no PDB can carry an STLport `_Vector_base` name.
   - The `long` instance follows by template structure from 0x00D38F30's one-PDB FableWin spelling `vector<long>(size_type)`, which is
     0x0050FA40's only caller.
   - 0x004CD9D0 keeps its own copy of the body, so retail did not fold these bodies. The landed "(ICF)" comment is wrong and is to be
     corrected.
   - The rename leaves `_Vector_base<void*>` naming 0x00450E3A alone.
   - No descriptive line: it is a std:: spelling.
   - The decl-only fable_containers.h opt-in is granted with it.
   - The row-local copy in CThingManager_OnLevelUnload_00525d90 that would read NEQ is listed debt (DEBT.tsv with a symeq census), and
     0x00525D90's port onto the shared header is queued.
   - DEF36 builds the run (evidence: `R35-1_EVIDENCE.md`).
2. **R35-2 accepted:** nf288 stays open for 0x005BDD39 / 0x00591E8C, and its text drops 0x0056FC5D. The agent's proposed line still named
   the address in `0x` form, and land_check's hold stage holds any address written that way. The coordinator respelt it as "the
   CTCInventoryExperience override", and nf386's def34 annotation the same way (GOTCHAS).
3. **R35-3 granted:** one run may carry 0x005F3BCF together with the six STL respell ports it needs:
   - 0x005F9452 / 0x00579842 (typed maps);
   - 0x005F8FBC / 0x005795EC (tree ctors);
   - 0x005F895F / 0x0057937C (tree-base ctors).
   stlport/fable_map.h is granted for opt-ins inside new `#ifdef`s only; no BEH brief names it.

## Coordinator checks
Header base unchanged since the agent's worktree (eabde307b4). The first land held the row (the nf288 text); after the respell, land_check
pre PASS, land 1, 0 held. pk 0 NEQ. Witness OK, no derived lines. Tracker shows exactly the 2 expected moves: 0x0053C965 split_unknown to
agree_std, 0x0056FC5D agree_unverified to agree_pdb. agree_pdb is now 33,730.

## Open (`PRIORITY def36`)
- R35-1's run: 0x0050FA40 and 0x00D38F30.
- R35-3's run: 0x005F3BCF plus the six STL ports.
- 0x0066E734 `??0CBase@NHeroInformationScreens@@QAE@XZ`.
- 0x00525D90's port.
- Campaign runs 4-5.
- The CWorld rows wait for the BEH lane.
