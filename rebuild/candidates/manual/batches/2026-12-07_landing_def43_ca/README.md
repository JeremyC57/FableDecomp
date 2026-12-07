# Landing DEF43 (2026-12-07): the `??1CItemVector` callee chain (ca), ConfiscateAllItemsOfType (cb), the CItem vector `_M_clear` / `__destroy_aux` (cd), GetTimeWieldedWeapon (cw)

Landing order ca, cb, cd, cw (8 rows).

| record | rows | kind |
|---|---|---|
| this (ca) | 0x005C2996 `vector<NInventory::CItem>::push_back`, 0x005BF9B5 `CCategory::GetAllInventoryItemsOfTypeInCategory`, 0x005BFA69 `GetAllInventoryItemsOfType` (protected const, `IBE`), 0x005BFC90 `GetBestFishWeight`, bottom up; new add-only `FABLE_RETAIL_CCATEGORY_ITEMSOFTYPE` in engine/CCategory.h; relabel | port |
| `..._def43_cb` | 0x005BFAC6 `ConfiscateAllItemsOfType` (nf303's key); T3 nf303 re-keyed (R43-1); 1 hand rewitness; relabel | port |
| `..._def43_cd` | 0x005C1F1F `vector<CItem>::_M_clear`, 0x005C18C6 `__destroy_aux<CItem*>` (CItem's dtor implicit, the TRANSFERIN form, F43-1); T3 nf409 retired (R43-3); relabel | port |
| `..._def43_cw` | 0x005C99BE `CTCInventoryWeapons::GetTimeWieldedWeapon`, self QAE to QBE (the PDB const); T3 access2 / nf317 / nf321 retired (R43-2) | port |

All eight rows are full ports. At HEAD, 7 of them failed strict headers; all now pass strict headers and strict leaf with RELOCATION_MATCH.

## Rulings
1. **R43-1, accepted:** cb re-keys nf303's ~vector line from 0x005BFAC6 (landed here) to 0x005C00A0 `~CTCInventoryBase`, which already
   carries nf303's other line. This line is the one that names 0x005BF77D's copy, so it stays until 0x005C00A0 and 0x005BF77D are ported
   (`PRIORITY def44`).
2. **R43-2, accepted:** cw retires the three 0x005C99BE lines (access2, nf317, nf321). They asked for the const self, which cw lands on the
   ported const callee chain.
3. **R43-3, accepted:** cd retires nf409's 0x005C18C6 line, the self-respell request it fulfils.

All five T3 changes were applied by exact content before `pre`.

## Coordinator checks
CCategory.h is unchanged since the agent's worktree; the change is add-only (7 lines). The agent's hdrcheck2 was `=same` on default and 25
macros, and its includer compare was 582 / 582 same. land_check pre PASS x4; land 4 + 1 + 2 + 1, 0 held. cb's hand line was applied after the
land, and the hand-line gate confirms it. pk 0 NEQ on all four. Witness OK on all four.

Derived line: cd's witness derived one leaf add, `??_GCItem@NInventory@@QAEPAXI@Z` onto 0x005C1390, whose manifest name is CItem's scalar
deleting destructor. It was applied (`..._def43_cd/DERIVED_TABLE_CHANGES_applied.tsv`).

Tracker: exactly the 8 expected moves before and after the derived line (`EXPECTED_MOVES_ALL_coordinator.tsv`). agree_pdb is now 33,956;
agree_std is 5,528.

## Open (`PRIORITY def44`)
- nf303's last rows, 0x005C00A0 / 0x005BF77D.
- The CItem vector chain: 0x005C0932 first, then 0x005C140E / 0x005C2013 / 0x005C10CC / 0x005C132C / 0x005C1474.
- DEF43's NAME_FIXES binders.
- 0x005F3DC6.
- F42-1 / F42-2.
- The nf308 primary bases.
- The narrow rows' full header ports.
- Campaign runs 4-5.
- 0x0062A180 + the CWorld rows.
- 0x0057A28B.
