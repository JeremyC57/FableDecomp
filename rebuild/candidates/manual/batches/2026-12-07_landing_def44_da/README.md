# Landing DEF44 (2026-12-07): `~CTCInventoryBase` and the CCategory vector (da), the CItem vector ctor / copy ctor / reserve / `__copy_ptrs` (vb / vr / vc), ConfiscateItems (cf)

Landing order da, vb, vr, cf, vc (9 rows).

| record | rows | kind |
|---|---|---|
| this (da) | 0x005C2A8E `__destroy_aux<CCategory*>` and 0x005C2C1F `~vector<CCategory>` (FableWin, one PDB) from made-up free functions; 0x0057A233 ConstructScreen to the FableWin spelling (one PDB; base vftable slot 77); 0x005C00A0 `~CTCInventoryBase` full port on the complete-method model (vtmi: 86 slots, `??_G` EQ); T3 nf303 ×2 re-keyed (R44-1); 1 hand rewitness; relabel | port |
| `..._def44_vb` | 0x005C0932 `_Vector_base<CItem>(n, a)`: its self names `NInventory::CItem` instead of a global CItem; 0x005C140E `vector<CItem>` copy ctor (Ego_r + FableWin); relabel | port |
| `..._def44_vr` | 0x005C2013 `vector<CItem>::reserve` (Ego_r + FableWin) on the existing `FABLE_RETAIL_STLP_VECTOR_RESERVE` / `_ALLOCATE_AND_COPY` opt-ins; relabel | port |
| `..._def44_cf` | 0x005BFB01 ConfiscateItems, the R38-1 narrow row, now a full port onto the shared headers | port |
| `..._def44_vc` | 0x005C1474 `__copy_ptrs<const CItem*, CItem*>` (template structure); relabel | port |

All nine rows pass strict headers and strict leaf (RELOCATION_MATCH / MATCH). No header changed.

## Rulings
1. **R44-1, accepted:** nf303's two lines, both keyed at 0x005C00A0 (ported here), move to rows that are still open:
   - Line 709 (census entry 468, the callers' stand-in binders of the destructor) moves to 0x005CD2FE `~CTCInventoryStats`, the last witness
     of `??1CTCInventoryBase_Retail@@`.
   - Line 851 (the `??1CItemVector` emitters) moves to 0x005BF77D, held by DEF44 (138 vs 123 instructions; F44-1). da deletes the
     `??1CItemVector` table line, and no landed object references it afterwards.

   The re-key was applied by exact content, pairing each old line with its new line on the same unit and reason prefix.

## Coordinator checks
land_check pre PASS x5; land 4 + 2 + 1 + 1 + 1, 0 held. da's hand line was applied after the land, and the hand-line gate confirms it. pk 0
NEQ on all five. Witness OK on all five. The agent's R41-1 census compiled 1,203 rows with no newly NEQ object.

Derived lines:
- Three leaf witness adds were applied, each binding the target's own manifest name: `~vector<CCategory>` to 0x005C2C1F,
  `_Vector_base<CItem>` to 0x005C0932, `reserve` to 0x005C2013.
- da's three slot lines: ConstructScreen to 0x0057A233 was applied (`DERIVED_TABLE_CHANGES_applied.tsv`). Two CONFLICT lines were skipped and
  queued (`DERIVED_skipped_conflict.txt`):
  - CTCInventoryBase `Copy` at 0x005BFB96 still has two old stand-in `?Copy@CTCInventoryBase@@` table lines.
  - The `??_E` line at 0x005C2D16, whose `??_G` self is still made-up.

Tracker: exactly the 11 expected moves before and after the derived lines (`EXPECTED_MOVES_ALL_coordinator.tsv`). agree_pdb is now 34,022;
agree_std is 5,534.

## Open (`PRIORITY def45`)
- nf303's last two rows, 0x005BF77D and 0x005CD2FE.
- DEF44's NAME_FIXES: 0x005C2086 / 0x005BF97D / 0x005C2C42 / 0x005C2D16 / 0x005C0436.
- The two stale `?Copy@CTCInventoryBase@@` lines at 0x005BFB96.
- DEF43's binders.
- 0x005F3DC6.
- F42-1 / F42-2.
- The nf308 primary bases.
- The narrow rows' full header ports.
- Campaign runs 4-5.
- 0x0062A180 + the CWorld rows.
- 0x0057A28B.
