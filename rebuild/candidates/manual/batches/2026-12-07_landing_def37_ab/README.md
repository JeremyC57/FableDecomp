# Landing DEF37 (2026-12-07): ab (CTCInventoryAbilities ctor), ie (CTCInventoryExperience ctor map), tm (0x00525D90 / 0x004CD9D0), hb (CBase secondary bases)

Landing order ab, ie, tm, hb.

| record | rows | kind |
|---|---|---|
| this (ab) | 0x005F3BCF CTCInventoryAbilities ctor onto the shared headers (add-only `FABLE_RETAIL_CTCINVENTORYABILITIES_CTOR_VSLOTS`, `FABLE_RETAIL_CTCINVENTORYBASE_LIFETIMES`; trailing `#pragma optimize("", on)`); deletes the made-up `??0CLongFillVector` / `??0CHeroAbilityDefEntryVector` / `??0CSpellCategoryComponentMap` lines and adds each target's own self (0x005F9BFE, 0x005F9452, 0x00579842) | port |
| `..._def37_ie` | 0x0057832D CTCInventoryExperience ctor: UpgradableAbilities typed as the STLport map; deletes `??0CAbilityComponentMap` | port (narrow) |
| `..._def37_tm` | 0x00525D90 onto stlport/fable_containers.h (retires its def36_vb DEBT line); 0x004CD9D0 "folded" comment corrected, full-self Leaf | port (narrow) / comment |
| `..._def37_hb` | 0x004E7CC3 / 0x00606D20: secondary base NHeroInformationScreens::CBase; deletes the CInventoryListenerBase / CInventoryMapListener ctor and `??_7` spellings; closes the two nf303 lines (R36-1) | port (narrow) |

## Rulings
1. **R37-1, accepted as listed debt (R27-2):** 11 vftable slots point at targets whose landed self or binder spelling is a stand-in, while
   the object emits the PDB spelling. Ten are in CTCInventoryAbilities' table 0x01256AD4; the eleventh is `vfunc_0` at 0x005FAF10 in
   CTCInventoryMap's secondary table. slotscreen marks them CONFLICT, so their derived adds are skipped (each would give its address a
   second spelling). The owners are queued for respelling (DEF38).
2. **R37-2, accepted:** 0x0057832D, 0x00525D90, 0x004E7CC3 and 0x00606D20 land as narrow ports. They fail strict headers (HEADER_POLICY)
   at HEAD and after the port alike, and the port removes made-up spellings without adding a new failure. The full class ports are queued;
   CThingManager.h belongs to the BEH lane.
3. **R37-3, accepted:** ab's trailing `#pragma optimize("", on)`. The leaf and the `??_G` are the same without it, but without it the
   copies at 0x00512630 and 0x0050FA40 read NEQ (`ab/evidence/NO_TRAILING_PRAGMA.txt`).
4. **R37-4 (coordinator), accepted as listed debt:** tm's pk finding. The row source defines a strong stand-in body of
   `?OnLevelsUnload@CThingManager@@QAEXABV?$vector@J...` (0x00525CD0), called from the leaf. It is NEQ at HEAD too (83 / 179 bytes there,
   91 / 179 after the port) and is listed in `..._tm/DEBT.tsv`. 0x00525CD0's own landed self still uses the made-up `CLongVector`, and its
   port (CThingManager.h, BEH lane) removes both. tm's witness ran alone.
5. **F37-1:** the landed CTCInventoryMagic dtor 0x0072DBE0 (`_PASS22_DTOR`) emits vftable slots 80 / 81 swapped. Retail 0x005BF654 is the
   `CThing&` AddItemToInventory. No slot line may be derived from that object until DEF38 fixes the header.

## Coordinator checks
Header bases unchanged since the agent's worktree (5da24717a4). hdrcheck2 `=same` (29 + 52 macros); all 542 landed includers preprocess the
same. land_check pre PASS x4; land 1 + 1 + 2 + 2, 0 held. The two nf303 lines were retired (`..._hb/T3_PULL.tsv`). pk 0 NEQ on ab / ie / hb
(ab and tm list NOADDR pick-any copies that may land, R524-1).

**Witness:** OK on all four. Derived slot lines: ab 28, ie 2, hb 9; slotscreen kept 24 and skipped the CONFLICT lines (R37-1). The
coordinator also skipped `?v00@CTCInventoryExperience@@WBDA@AEXXZ`, a made-up stand-in spelling (`DERIVED_skipped_made_up.tsv`), and
applied the other 23 (`DERIVED_TABLE_CHANGES_applied.tsv`).

**Tracker:** exactly the 8 expected moves:
- 0x00512630 / 0x005F9BFE to agree_std.
- 0x005F9452 / 0x00579842 / 0x0066E734 / 0x01243558 / 0x01257A84 to agree_pdb.
- 0x005BC68D (untracked) to agree_pdb, from the ProcessButtonXPressed slot line.

agree_pdb is now 33,781. DEF37's `vtmi.py` (vtgate2 for multiple-inheritance vftables) is kept in `tools/` and in the shared coordinator
tools.

## Open (`PRIORITY def38`)
- R37-1's 11 slot owners.
- F37-1.
- 0x008B3350 (BEH45's header request).
- The rest of 0x0057832D (four map ctors, the list ctor).
- The dtor 0x005F3CFE.
- The primary bases of 0x004E7CC3 / 0x00606D20 (T3 nf308).
- Campaign runs 4-5.
- 0x00525CD0 (BEH lane, CThingManager.h).
